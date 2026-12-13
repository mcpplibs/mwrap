#!/usr/bin/env python3
"""Who made a pull request or an issue: the labels `ai`, `ai-and-human` and `human`, and the comments that change them.

    authorship.py            run by .github/workflows/authorship.yml on the event in $GITHUB_EVENT_PATH

The labels say how the work was made. They are a transparency signal, never a gate: nothing is refused for being `ai`.
mwrap welcomes an AI and a person working together; what it asks is that a person confirms and accepts the result.

    ai             made by an agent; no person has accepted it yet
    ai-and-human   an agent and a person worked on it, and the person reviewed it and accepts it
    human          written by a person

How a label is chosen (docs/contributing.md, "Who made it"):

- the body of the pull request or issue names the agent and the model (`Agent:` and `Model:`; the issue forms ask for
  them), or says `none`; or a commit carries an agent's trailer (`Co-Authored-By: Claude ...`). That sets `ai` or `human`,
  once, when no authorship label exists yet. A body that says nothing gets a reminder and no label.
- an agent's pull request that is opened ready (not a draft) gets a comment saying so: it is not confirmed until its author
  takes it out of draft or comments `/reviewed`.
- the author (or anyone who can write to the repository) comments `/human`, `/ai` or `/ai-and-human` to set it by hand.
- the author comments `/reviewed`, or takes a draft pull request out of draft ("Ready for review"): that is the person's
  confirmation that they read the change and saw the state of CI, and `ai` becomes `ai-and-human`.

The decision is `plan()`, a function of plain data (tested in tools/tests/test_authorship.py); the rest reads the event and
calls the GitHub API with `gh`. The workflow runs from the default branch and never checks out the pull request's code.
"""

from __future__ import annotations

import json
import os
import re
import subprocess
import sys
from dataclasses import dataclass, field

LABELS = {
    "ai": ("a371f7", "Made by an AI agent; a person has not accepted it yet"),
    "ai-and-human": ("1f6feb", "An AI agent and a person worked on it; the person reviewed and accepts it"),
    "human": ("2da44e", "Written by a person"),
    "add-library": ("0e8a16", "Add a library to the collection"),
}
AUTHORSHIP = ("ai", "ai-and-human", "human")
COMMANDS = {"/human": "human", "/ai": "ai", "/ai-and-human": "ai-and-human"}
REVIEWED = "/reviewed"
TRUSTED = ("OWNER", "MEMBER", "COLLABORATOR")
AGENTS = ("claude", "copilot", "codex", "gemini", "cursor", "aider", "devin", "windsurf", "cline", "chatgpt", "openai", "anthropic")
NONE = {"", "none", "no", "n/a", "na", "-", "—", "human", "me", "myself", "no response", "_no response_"}

REMINDER = ("Which agent and model made this, if any? Add a line `Agent: <name, or none>` and `Model: <id, or none>` to the "
            "description, or comment `/human`, `/ai` or `/ai-and-human`. The label is for transparency; nothing is refused for it.")

NOT_DRAFT = ("This pull request is made with an agent (label `ai`) but is not a draft, so nobody has confirmed it yet. An agent opens a "
             "draft (`gh pr ready <number> --undo` puts this one back). The author then reads all of it, looks at CI, and takes it out of "
             "draft (\"Ready for review\") or comments `/reviewed`: that is the confirmation, and `ai` becomes `ai-and-human`.")


@dataclass
class Plan:
    """What to do: labels to put and take away, and a comment to post."""
    add: list[str] = field(default_factory=list)
    remove: list[str] = field(default_factory=list)
    comment: str | None = None


def field_value(text: str, name: str) -> str | None:
    """The value of `Agent:` / `**Agent**: x` / `- Agent: x` in a body, or of a `### Agent` heading of an issue form;
    None when the body does not have it. The field may start a line or follow a short label and a `·` or `|`
    (`**Who made it**: Agent: x  ·  Model: y`, the form older descriptions use); the value ends at the next `·`, `|` or line end."""
    text = text or ""
    line = re.search(rf"(?:^|[·|])[ \t>*_-]*(?:[^\n:·|]{{0,40}}:[ \t]*)?{name}[ \t]*[*_]*[ \t]*:[ \t]*[*_]*([^\n·|]*)",
                     text, re.IGNORECASE | re.MULTILINE)
    if line:
        return line.group(1).strip(" \t*_`")
    heading = re.search(rf"^###[ \t]+{name}[ \t]*\n+(.*?)(?:\n###|\Z)", text, re.IGNORECASE | re.MULTILINE | re.DOTALL)
    if heading:
        return heading.group(1).strip(" \t*_`\n")
    return None


def declared(body: str) -> str | None:
    """'ai' when the body names an agent, 'human' when it says there is none, None when it does not say (or leaves the template's
    placeholder)."""
    agent = field_value(body, "Agent")
    if agent is None:
        return None
    if agent.startswith("<"):
        return None  # the placeholder of the template, not filled in: nobody said
    return "human" if agent.lower() in NONE else "ai"


def trailers_ai(messages: list[str]) -> bool:
    """A commit that an agent signed: `Co-Authored-By: Claude ...`, `Generated with Claude Code`."""
    for message in messages:
        for line in message.splitlines():
            low = line.strip().lower()
            if low.startswith(("co-authored-by:", "generated with", "generated by", "assisted-by:")) and any(a in low for a in AGENTS):
                return True
    return False


def command(comment: str) -> str | None:
    """The first command at the start of a line of a comment."""
    for line in (comment or "").splitlines():
        word = line.strip().split(" ")[0].lower() if line.strip() else ""
        if word in COMMANDS or word == REVIEWED:
            return word
    return None


def current(labels: list[str]) -> str | None:
    found = [label for label in labels if label in AUTHORSHIP]
    return found[0] if found else None


def setting(label: str, labels: list[str]) -> Plan:
    """Put `label` and take the other authorship labels away."""
    return Plan(add=[] if label in labels else [label], remove=[x for x in labels if x in AUTHORSHIP and x != label])


def plan(event: dict) -> Plan:
    """The decision. `event` is plain data:
    name        pull_request_target | issues | issue_comment
    action      opened, edited, reopened, synchronize, ready_for_review, created
    is_pr, draft, body, labels, author, sender (who caused the event), sender_is_bot
    comment, commenter, association                       (issue_comment)
    commit_messages                                       (a pull request)
    head, ci                                              (ready_for_review: the head commit and the state of the `CI` check)
    """
    labels = event.get("labels", [])
    have = current(labels)
    if event.get("sender_is_bot"):
        return Plan()

    if event["name"] == "issue_comment":
        verb = command(event.get("comment", ""))
        if verb is None:
            return Plan()
        allowed = event["commenter"] == event["author"] or event.get("association") in TRUSTED
        if not allowed:
            return Plan()
        if verb == REVIEWED:
            if not event.get("is_pr"):
                return Plan()
            result = setting("ai-and-human", labels) if have == "ai" else Plan()
            result.comment = confirmation(event["commenter"], event.get("head"), event.get("ci"), "commented `/reviewed`")
            return result
        return setting(COMMANDS[verb], labels)

    if event.get("action") == "ready_for_review":
        if event["sender"] != event["author"]:
            return Plan()
        result = setting("ai-and-human", labels) if have == "ai" else Plan()
        result.comment = confirmation(event["sender"], event.get("head"), event.get("ci"), "took it out of draft")
        return result

    if have is not None:
        return Plan()  # chosen already, by the body or by a person: edits and pushes do not take it back
    evidence = declared(event.get("body", ""))
    if trailers_ai(event.get("commit_messages", [])):
        evidence = "ai"
    if evidence is None:
        return Plan(comment=REMINDER) if event.get("action") == "opened" else Plan()
    opened = event.get("action") in ("opened", "reopened")
    # An agent's pull request that was opened ready: say once that the confirmation has not happened.
    return Plan(add=[evidence], comment=NOT_DRAFT if evidence == "ai" and event.get("is_pr") and opened and not event.get("draft", True) else None)


def confirmation(person: str, head: str | None, ci: str | None, how: str) -> str:
    sha = f" at `{head[:7]}`" if head else ""
    state = {"success": "CI is green", None: "CI has not reported"}.get(ci, f"CI is `{ci}`")
    warning = "" if ci == "success" else "\n\nCI was not green when this was confirmed: check it before merging."
    return (f"@{person} {how}{sha}: they read the change and saw that {state}. "
            f"A label `ai` becomes `ai-and-human`; the review and the merge are the code owner's.{warning}")


# ---- the GitHub side -------------------------------------------------------------------------------------------------

def gh(*arguments: str, data: dict | None = None) -> str:
    command_line = ["gh", "api", *arguments]
    if data is not None:
        command_line += ["--input", "-"]
    result = subprocess.run(command_line, input=json.dumps(data) if data is not None else None, capture_output=True, text=True)
    if result.returncode != 0:
        print(f"gh api {' '.join(arguments)}: {result.stderr.strip()}", file=sys.stderr)
    return result.stdout


def ensure_labels(repo: str) -> None:
    for name, (color, description) in LABELS.items():
        gh(f"repos/{repo}/labels", "-X", "POST", data={"name": name, "color": color, "description": description})  # 422: it exists


def context(name: str, payload: dict, repo: str) -> dict:
    item = payload.get("pull_request") or payload.get("issue") or {}
    is_pr = "pull_request" in payload or bool(item.get("pull_request"))
    event = {
        "name": name, "action": payload.get("action"), "is_pr": is_pr,
        "body": item.get("body") or "", "labels": [label["name"] for label in item.get("labels", [])],
        "draft": bool(item.get("draft")), "author": item["user"]["login"], "sender": payload["sender"]["login"],
        "sender_is_bot": payload["sender"].get("type") == "Bot",
    }
    if name == "issue_comment":
        comment = payload["comment"]
        event |= {"comment": comment.get("body") or "", "commenter": comment["user"]["login"],
                  "association": comment.get("author_association")}
    number = item["number"]
    if is_pr and (event["action"] in ("opened", "reopened", "synchronize") or name == "issue_comment" or event["action"] == "ready_for_review"):
        pull = json.loads(gh(f"repos/{repo}/pulls/{number}") or "{}")
        event["head"] = pull.get("head", {}).get("sha")
        commits = json.loads(gh(f"repos/{repo}/pulls/{number}/commits", "--paginate") or "[]")
        event["commit_messages"] = [c["commit"]["message"] for c in commits]
        if event["head"]:
            runs = json.loads(gh(f"repos/{repo}/commits/{event['head']}/check-runs") or "{}").get("check_runs", [])
            ci = [r for r in runs if r["name"] == "CI"]
            event["ci"] = (ci[0].get("conclusion") or "pending") if ci else None
    return event


def main() -> int:
    repo = os.environ["GITHUB_REPOSITORY"]
    name = os.environ["GITHUB_EVENT_NAME"]
    with open(os.environ["GITHUB_EVENT_PATH"], encoding="utf-8") as stream:
        payload = json.load(stream)
    event = context(name, payload, repo)
    decision = plan(event)
    number = (payload.get("pull_request") or payload["issue"])["number"]
    print(f"{name} {event['action']} #{number}: {decision}")
    if decision.add:
        ensure_labels(repo)
        gh(f"repos/{repo}/issues/{number}/labels", "-X", "POST", data={"labels": decision.add})
    for label in decision.remove:
        gh(f"repos/{repo}/issues/{number}/labels/{label}", "-X", "DELETE")
    if decision.comment:
        gh(f"repos/{repo}/issues/{number}/comments", "-X", "POST", data={"body": decision.comment})
    return 0


if __name__ == "__main__":
    sys.exit(main())
