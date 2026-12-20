<!--
Short lines, not paragraphs: one fact per bullet, one section per topic. Long output (logs, lists) goes under <details>.
Delete the comments. An agent opens a draft: `gh pr create --draft`.
-->
Closes #<issue>

## What this adds
- Library: `<library>` `<upstream version>`
- Kind: built in / moved in from `<repo>@<tag>` / standalone wired in
- Touches: this library only (`modules/`, `upstreams/`, `templates/`, its descriptor, catalog entry, feature and umbrella entry)

## Who made it
- Agent: <name, or none>
- Model: <id, or none>

<!-- The label `ai`, `ai-and-human` or `human` follows from these two lines; comment `/human`, `/ai` or `/ai-and-human` to change it. -->

## Before it was opened
Tick what ran; leave the rest open and say why. macOS and Windows are CI's.

- [ ] `python3 tools/test_module.py <lib>`, GCC and Clang (`-- --toolchain llvm@23.1.3`)
- [ ] `python3 tools/test_template.py <lib>`
- [ ] `gen_umbrella.py`, `gen_readme.py`, `check_repo.py`, `compat_index.py check`, the tools' unit tests

Ran on: <OS, mcpp version, toolchains>

## Checklist
- [ ] One library, one pull request
- [ ] Opened as a draft if an agent made it

<!-- Optional sections. Delete the ones that do not apply. -->

## Outside the library (optional)
Only when the pull request has to change something that is not this library's: `.github/actions/setup-xlings` (the pinned mcpp and Python: it tests every library), `tools/`, `.github/`, `docs/`.

| File | Why it cannot wait | What ran with it |
|---|---|---|

## Deviations (optional)
A rule not followed, per [the rules](../docs/contributing.md#when-a-rule-does-not-fit):

| Rule | Reason | What covers it | Until |
|---|---|---|---|

## Confirming it
The author reads all of it, looks at CI, then takes the draft out of draft ("Ready for review") or comments `/reviewed`: the bot
records the commit and the state of CI, and `ai` becomes `ai-and-human`. Then a code owner reviews it. An agent does not confirm.
