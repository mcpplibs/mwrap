"""python3 -m unittest discover -s tools/tests"""

import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from authorship import NOT_DRAFT, Plan, command, declared, field_value, plan, trailers_ai  # noqa: E402


def pr(**kw):
    base = {"name": "pull_request_target", "action": "opened", "is_pr": True, "body": "", "labels": [], "author": "dev",
            "sender": "dev", "sender_is_bot": False, "commit_messages": [], "draft": True}
    return base | kw


def comment(text, who="dev", association="NONE", **kw):
    return pr(name="issue_comment", action="created", comment=text, commenter=who, association=association, **kw)


class Declared(unittest.TestCase):
    def test_a_named_agent_is_ai(self):
        self.assertEqual(declared("Agent: Claude Code\nModel: claude-sonnet-5-5"), "ai")
        self.assertEqual(declared("**Agent**: Codex"), "ai")
        self.assertEqual(declared("- Agent: Cursor"), "ai")

    def test_none_is_human(self):
        for text in ("Agent: none", "agent: None", "Agent:", "Agent: n/a", "**Agent**: _none_"):
            self.assertEqual(declared(text), "human", text)

    def test_the_placeholder_of_the_template_is_not_a_declaration(self):
        self.assertIsNone(declared("Agent: <name, or none>"))  # left as it was: nobody said

    def test_the_inline_form_of_older_descriptions(self):
        body = "**Who made it**: Agent: Claude Code  \u00b7  Model: deepseek-flash"
        self.assertEqual(field_value(body, "Agent"), "Claude Code")
        self.assertEqual(field_value(body, "Model"), "deepseek-flash")
        self.assertEqual(declared(body), "ai")
        self.assertEqual(declared("**Who made it**: Agent: none  \u00b7  Model: none"), "human")
        self.assertEqual(declared("Agent: none | Model: none"), "human")

    def test_the_lines_of_the_template(self):
        self.assertEqual(declared("## Who made it\n- Agent: Claude Code\n- Model: x"), "ai")
        self.assertEqual(declared("## Who made it\n- Agent: none\n- Model: none"), "human")

    def test_the_pull_request_template_as_it_stands_says_nothing(self):
        template = (Path(__file__).resolve().parents[2] / ".github" / "pull_request_template.md").read_text(encoding="utf-8")
        self.assertIsNone(declared(template))  # placeholders: nobody said
        self.assertEqual(declared(template.replace("<name, or none>", "Codex").replace("<id, or none>", "x")), "ai")
        self.assertEqual(declared(template.replace("<name, or none>", "none").replace("<id, or none>", "none")), "human")

    def test_silence_is_none(self):
        self.assertIsNone(declared("a body that says nothing"))
        self.assertIsNone(declared(""))

    def test_an_issue_form_heading(self):
        self.assertEqual(declared("### Library\n\nstb\n\n### Agent\n\nClaude Code\n\n### Model\n\nx"), "ai")
        self.assertEqual(declared("### Agent\n\n_No response_\n\n### Model\n\n_No response_"), "human")
        self.assertEqual(field_value("### Model\n\nclaude-sonnet-5-5", "Model"), "claude-sonnet-5-5")


class Trailers(unittest.TestCase):
    def test_an_agent_trailer(self):
        self.assertTrue(trailers_ai(["fix\n\nCo-Authored-By: Claude <noreply@anthropic.com>"]))
        self.assertTrue(trailers_ai(["x\n\nGenerated with Claude Code"]))
        self.assertTrue(trailers_ai(["x\n\nco-authored-by: GitHub Copilot"]))

    def test_a_person_is_not_an_agent(self):
        self.assertFalse(trailers_ai(["x\n\nCo-Authored-By: Ada Lovelace <ada@example.org>", "plain"]))


class NotADraft(unittest.TestCase):
    def test_an_agents_pull_request_opened_ready_is_told_once(self):
        self.assertEqual(plan(pr(body="Agent: Claude Code", draft=False)), Plan(add=["ai"], comment=NOT_DRAFT))
        self.assertEqual(plan(pr(body="x", draft=False, commit_messages=["x\n\nCo-Authored-By: Claude"])), Plan(add=["ai"], comment=NOT_DRAFT))

    def test_a_draft_a_person_and_a_push_are_not(self):
        self.assertEqual(plan(pr(body="Agent: Claude Code", draft=True)), Plan(add=["ai"]))
        self.assertEqual(plan(pr(body="Agent: none", draft=False)), Plan(add=["human"]))
        self.assertEqual(plan(pr(body="Agent: Claude Code", draft=False, action="synchronize", labels=["ai"])), Plan())
        self.assertEqual(plan(pr(body="Agent: Claude Code", draft=False, action="edited")), Plan(add=["ai"]))


class Command(unittest.TestCase):
    def test_a_command_starts_a_line(self):
        self.assertEqual(command("looks good\n/reviewed"), "/reviewed")
        self.assertEqual(command("/Human please"), "/human")
        self.assertIsNone(command("I will not type /reviewed here"))
        self.assertIsNone(command(""))


class Automatic(unittest.TestCase):
    def test_a_declared_agent_gets_ai(self):
        self.assertEqual(plan(pr(body="Agent: Claude Code")), Plan(add=["ai"]))

    def test_none_gets_human(self):
        self.assertEqual(plan(pr(body="Agent: none")), Plan(add=["human"]))

    def test_a_trailer_beats_a_body_that_says_none(self):
        self.assertEqual(plan(pr(body="Agent: none", commit_messages=["x\n\nCo-Authored-By: Claude"])), Plan(add=["ai"]))

    def test_silence_gets_a_reminder_once(self):
        self.assertIsNotNone(plan(pr(body="nothing")).comment)
        self.assertEqual(plan(pr(body="nothing", action="edited")), Plan())

    def test_a_label_that_exists_is_kept(self):
        self.assertEqual(plan(pr(body="Agent: none", labels=["ai-and-human"])), Plan())
        self.assertEqual(plan(pr(body="Agent: Claude", labels=["human"], action="synchronize")), Plan())

    def test_a_bot_changes_nothing(self):
        self.assertEqual(plan(pr(body="Agent: x", sender_is_bot=True)), Plan())


class Commands(unittest.TestCase):
    def test_the_author_sets_a_label_and_the_others_go(self):
        self.assertEqual(plan(comment("/human", labels=["ai"])), Plan(add=["human"], remove=["ai"]))
        self.assertEqual(plan(comment("/ai-and-human", labels=["ai", "human"])), Plan(add=["ai-and-human"], remove=["ai", "human"]))

    def test_a_label_already_there_is_not_added_again(self):
        self.assertEqual(plan(comment("/ai", labels=["ai"])), Plan())

    def test_a_stranger_cannot(self):
        self.assertEqual(plan(comment("/human", who="someone", labels=["ai"])), Plan())

    def test_a_maintainer_can_for_another_author(self):
        for association in ("OWNER", "MEMBER", "COLLABORATOR"):
            self.assertEqual(plan(comment("/human", who="m", association=association, labels=["ai"])).add, ["human"])

    def test_reviewed_turns_ai_into_ai_and_human(self):
        result = plan(comment("/reviewed", labels=["ai"], head="abcdef1234", ci="success"))
        self.assertEqual((result.add, result.remove), (["ai-and-human"], ["ai"]))
        self.assertIn("abcdef1", result.comment)
        self.assertIn("CI is green", result.comment)
        self.assertNotIn("not green", result.comment)

    def test_reviewed_says_when_ci_was_not_green(self):
        result = plan(comment("/reviewed", labels=["ai"], head="abcdef1234", ci="failure"))
        self.assertIn("not green", result.comment)
        self.assertEqual(result.add, ["ai-and-human"])

    def test_reviewed_keeps_human_and_an_issue_has_no_review(self):
        self.assertEqual(plan(comment("/reviewed", labels=["human"], head="a", ci="success")).add, [])
        self.assertEqual(plan(comment("/reviewed", labels=["ai"], is_pr=False)), Plan())


class Ready(unittest.TestCase):
    def test_the_author_taking_it_out_of_draft_confirms(self):
        result = plan(pr(action="ready_for_review", labels=["ai"], head="0123456789", ci="success"))
        self.assertEqual((result.add, result.remove), (["ai-and-human"], ["ai"]))
        self.assertIn("0123456", result.comment)

    def test_someone_else_taking_it_out_of_draft_is_not_a_confirmation(self):
        self.assertEqual(plan(pr(action="ready_for_review", labels=["ai"], sender="maintainer")), Plan())

    def test_a_human_pull_request_stays_human(self):
        result = plan(pr(action="ready_for_review", labels=["human"], head="a", ci="success"))
        self.assertEqual((result.add, result.remove), ([], []))

    def test_ci_that_has_not_reported_is_said(self):
        self.assertIn("not reported", plan(pr(action="ready_for_review", labels=["ai"], head="abcdefg", ci=None)).comment)


if __name__ == "__main__":
    unittest.main()
