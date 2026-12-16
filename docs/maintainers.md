# Maintainers

[简体中文](zh/maintainers.md)

Who answers for what in the collection, how a contributor grows into the maintainer of a library, and how that is applied for.
The collection is kept up by its contributors; this page is the way in.

## Roles

| Role | Answers for | Named in |
|---|---|---|
| Repository maintainer | the specification, the tools, CI, admission, releases; a library nobody else maintains | the table below |
| Submitter | one pull request: the library it adds, and the author's confirmation that it was reviewed by hand | the pull request |
| Associate maintainer | one built-in library, from the day it is added: its issues, its upstream pin, its tests and templates | `associate-maintainers` of its catalog entry |
| Maintainer | the same library, with review of its changes | `maintainers` of its catalog entry |
| Inactive maintainer | nothing until they are active again | `inactive-maintainers` of its catalog entry |

| Repository maintainer | Answers for |
|---|---|
| [@Sunrisepeak](https://github.com/Sunrisepeak) | specification, tools, CI, admission, releases |

The repository maintainer also does the periodic work no developer is asked to do: adds the CN mirrors of the descriptors, and reads the issue the weekly full run opens when it fails. CN mirror maintenance is separate from adding or migrating a library: library pull requests keep the descriptor's plain upstream URL, and the maintainer uploads the same archive to gitcode `mcpp-res` with gitany (`python3 tools/cn_mirror.py plan <lib>@<version>` builds the plan and verifies the digest; `verify` checks the uploaded bytes) and then updates that version entry to `{ GLOBAL, CN }` with the next revision comment. The account used has write access to the `mcpp-res` organization; writes are rehearsed with `gitany mirror --dry-run` first.

A standalone library is maintained in its own repository, `mcpplibs/<lib>-m`, by that repository's maintainers; the rest of this
page is about the built-in libraries.

## The states of a maintainer

```text
submit a library
      │
      ▼
associate maintainer ── application confirmed ──▶ maintainer
      │                                                │
      │ no activity for six months                     │ no activity for six months
      ▼                                                ▼
              inactive maintainer
      │
      └── active again: back to the state they had
```

- **Associate maintainer.** The submitter of a built-in library is its associate maintainer by default; the add-a-library issue
  names them and the pull request records them. They do the work of a maintainer, and their changes are reviewed like anyone's:
  the repository maintainer reviews and merges, and no review authority or repository access comes with the state. A library
  that was moved in has the repository maintainer as its maintainer until someone applies.
- **Maintainer.** Someone whose [application](#applying) was confirmed. They review the changes to their library together with
  the repository maintainer. Authority is configured only after the application issue is confirmed, and for that library only:
  the catalog entry, the review routing of its directories (`modules/<lib>/`, `templates/<lib>/`, `templates/<lib>-*/`,
  `upstreams/<lib>/`, `include/mwrap/<lib>/`) and the repository access. The application issue is the record; one pull request
  moves the login into `maintainers` and runs `python3 tools/gen_codeowners.py`
  ([how review is routed](branch-protection.md#who-reviews)).
- **Active.** A maintainer or associate is active when they made at least one commit, opened a pull request or reviewed one in
  this repository in the last six months. The state is meant to be about their library; the rule counts any of it.
- **Inactive.** No such activity for six months. The repository maintainer moves the person to `inactive-maintainers` (checked at
  each release; *proposed*), and removes the review routing and access that were configured. The library goes back to the
  repository maintainer, who stays listed in `maintainers`. When they are active again, one comment on an issue returns them to
  the state they had; nothing is applied for twice. Stepping down is the same move, at the person's own request.

## What a maintainer does

Two halves, and they weigh the same: a maintainer who only writes code, or only writes about the library, is half of one.

| Half | The work |
|---|---|
| Technical maintenance | answer the library's issues, review its pull requests, move the upstream pin, keep the tests, the templates and the macro mappings right on every platform CI tests |
| Technical outreach and ecosystem building | technical articles, videos and tutorials about the library as a module; real projects built on it; answers where its users ask |

An associate maintainer does the first half from the first day. The second half is what they grow into before applying.

## The path

Start from what is simple and from what interests you; learn a library as you go. Nothing here asks for code first.

| Step | What you do | What shows it |
|---|---|---|
| Use | build something with the module; read its README and tests | a project, an issue that reports a real problem |
| Triage | answer issues of the library: reproduce, ask for what is missing, point to the README or the upstream | comments on issues |
| Review | read pull requests of the library, comment on them, learn the design and the rules by reading them | review comments; approvals are not needed yet |
| Fix | take the obvious problems and bugs: a wrong export, a macro mapping, a stale test or template | merged pull requests |
| Keep up | maintain the library over time: pin moves, tests, issues; for a submitter this starts with the day the library is added | merged pull requests, answered issues |
| Share | write or record how to use the library as a module; build something with it in public | articles, videos, tutorials, projects, linked |
| Apply | judge for yourself that you know the library and its rules well enough, and that you want to maintain it | the application issue |

A newcomer, and a contributor who works mainly with an AI, begins at Triage and Review: these teach the project's design and
rules with the least risk. Then the fixes follow, and they are also the pull requests the application counts.

### Issues, pull requests and AI

- An issue opened by an AI agent may be answered by an AI.
- A comment written by a person is answered by a person. An AI only supplements: a summary, a lookup, a draft, a log read. The
  person reads it and posts it under their own name; an answer that is mostly an AI's draft says so.
- A pull request is reviewed by a person whoever wrote it, as [the pull request template](../.github/pull_request_template.md)
  asks of its author. Review a change that an AI wrote the way you review any other: read every line. The export audit and the
  tests are evidence, not a verdict. Look for a test that only asserts what it set up, an export edited so that the audit passes,
  and a macro mapping that changes when an argument is evaluated.

## Applying

One application is one library, an [application issue](https://github.com/mcpplibs/mwrap/issues/new?template=maintainer-application.yml).
The repository maintainer decides on the issue, in the open, and the configuration follows the decision, not the other way round.

**The default conditions.**

- At least three merged pull requests to this repository in the last six months.
- Contributions to the library in both halves, linked: pull requests, issue and review work for the first; articles, videos,
  tutorials or projects that are public for the second.
- A self-assessment: you know the library and its rules, and you can review other developers' changes and AI-written ones. The
  form lists what that means and asks for one review you did.
- Your willingness, and a plan for both halves.

**A recommendation.** An existing maintainer of the collection who knows your work may recommend you, with their reasons, and you
may apply without meeting every default condition. A recommendation with reasons is considered; an application that meets the
conditions is the better case, and is the one this page describes.

**Where it comes from.** The submitter of a library is its associate maintainer from the start, so for them the path is the
library itself: its pull request counts as the first, and the library's maintenance as the rest.

## Tools

`python3 tools/check_repo.py` holds the catalog's lists: each is a list of GitHub logins, a person is in one list, a built-in
library has a maintainer or an associate maintainer, and `.github/CODEOWNERS` is what the maintainers say. `python3 tools/new_lib.py builtin ... --associate-maintainer <login>` writes the
submitter into the entry. The activity of a person, and whether an application's links and conditions hold, is read with `gh` by
[the skill `mwrap-maintainer-activity`](../.agents/skills/mwrap-maintainer-activity/SKILL.md): ask an agent to check an application
issue, or to run the six-month check. It reads and reports; the decision is the repository maintainer's.

How to add a library · 如何加库: [contributing.md](contributing.md) · [zh/contributing.md](zh/contributing.md).
