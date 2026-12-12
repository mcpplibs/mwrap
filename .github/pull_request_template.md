Closes #<issue>

**What this adds**: <library> <upstream version>; built in / moved in from `<repo>@<tag>` / standalone wired in

**Who made it**: Agent: <name, or none>  ·  Model: <id, or none>
(The label `ai`, `ai-and-human` or `human` follows from this; comment `/human`, `/ai` or `/ai-and-human` to change it.)

**Before it was opened** (the author, or the agent for the author): the tests ran with GCC and Clang
(`python3 tools/test_module.py <lib>`, and `-- --toolchain llvm@23.1.3`), and `gen_umbrella.py`, `gen_readme.py`,
`check_repo.py` pass. Say here what ran where; macOS and Windows are CI's.

**Deviations** from [the rules](../docs/contributing.md#when-a-rule-does-not-fit): `none`, or each one: the rule, the reason,
what covers its place, until when (or the issue that closes it).

**Confirming it**: a pull request made with an agent is a draft. Read all of it, look at CI, then take it out of draft
("Ready for review"), or comment `/reviewed`. That is the confirmation: the author read this commit and saw the state of CI
(the bot records both), and a label `ai` becomes `ai-and-human`. Then a code owner reviews it.
