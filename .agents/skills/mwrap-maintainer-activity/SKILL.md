---
name: mwrap-maintainer-activity
description: Read a person's activity in the mwrap collection (mcpplibs/mwrap) with gh - for a maintainer application (do the default conditions hold, are the links real), for the six-month check of active and inactive maintainers, or for a candidate list before a release. Read-only; the decision is the repository maintainer's. Use when asked to check, verify or review a maintainer application or someone's activity, or to find inactive maintainers.
---

# Read a person's activity

The rules are [docs/maintainers.md](../../../docs/maintainers.md): a maintainer or associate maintainer is **active** with at
least one commit, pull request or pull request review in this repository in the last six months; an application's **default
conditions** are three merged pull requests in six months, contributions in both halves (technical maintenance, technical
outreach and ecosystem building), a self-assessment, and a plan. This skill gathers the facts with `gh`. It reads public data
and writes nothing: no comment, no label, no change to `catalog.toml`, unless the user asks for that step afterwards.

Needs `gh` logged in. Set `R=mcpplibs/mwrap`, `L=<login>`, `SINCE=$(date -d '6 months ago' +%F)` (macOS: `date -v-6m +%F`).

## 1. The facts

```sh
# merged pull requests (squash merges keep the author); which directories each touched
gh pr list -R $R --author $L --state merged --search "merged:>=$SINCE" --limit 100 \
  --json number,title,mergedAt,files \
  --jq '.[] | {number, title, mergedAt, dirs: ([.files[].path | split("/")[0:2] | join("/")] | unique)}'

# commits (counts what is on main, whoever merged it)
gh api "repos/$R/commits?author=$L&since=${SINCE}T00:00:00Z&per_page=100" --jq 'length'

# pull request reviews in this repository
gh api graphql -f l=$L -f from="${SINCE}T00:00:00Z" -f query='query($l:String!,$from:DateTime!){user(login:$l){
  contributionsCollection(from:$from){pullRequestReviewContributions(first:100){nodes{occurredAt
  pullRequest{number url repository{nameWithOwner}}}}}}}' \
  --jq '.data.user.contributionsCollection.pullRequestReviewContributions.nodes[]
        | select(.pullRequest.repository.nameWithOwner=="'$R'") | .pullRequest.url'

# issues and pull requests the person commented on, and issues they opened
gh search issues --repo $R --commenter $L --updated ">=$SINCE" --json number,title,url --limit 100
gh search issues --repo $R --author $L --created ">=$SINCE" --json number,title,url --limit 100
```

A library's share is the `dirs` that name it: `modules/<lib>`, `templates/<lib>*`, `upstreams/<lib>`, `include/mwrap/<lib>`.
A pull request by a bot does not count. The review search finds reviews GitHub records as reviews; a person who commented
without submitting a review shows in the last command only.

## 2. For an application issue

`gh issue view <n> -R $R --json title,body,author,labels,comments`. Then:

1. The applicant is the issue's author; the library is the one the form names, and `catalog.toml` has it as `builtin`.
2. Their standing: the login is in the library's `associate-maintainers`, or they claim to be a contributor; check it.
3. Every link in the application is real: a pull request is merged, is **by the applicant**, and touches what they say it
   does (`gh pr view <n> -R $R --json author,mergedAt,state,files`). Links to articles, videos and projects: open them, say
   what each is and whether it is about this library as a module. Do not take a count from the text of the application.
4. The default conditions, one line each: three merged pull requests in the window (how many; how many on this library), the
   technical half, the outreach half, the self-assessment answered, the plan, the recommendation (who, whether they are a
   maintainer in `catalog.toml`).
5. What you cannot judge, and leave to the repository maintainer: whether the review example found a real problem, whether the
   outreach is good, whether the person knows the library. Name the links to read; do not rate them.

## 3. For the six-month check

For each login in `maintainers` and `associate-maintainers` of `catalog.toml` (the repository maintainer's own entries are not
checked), run section 1 and report **active** (at least one of the three) or **inactive**, with the latest activity and its
link. For each **inactive-maintainers** login, report whether they are active again. Propose the moves as a list; a move is a
pull request that edits `catalog.toml` (and, once configured, the review routing and access), made by the repository maintainer
or by you when asked. The state is about the repository, not one library; say when a person is active but not on their library.

## 4. The report

```text
<login> — <library> — <active | inactive | application>   window: <SINCE> to today
merged pull requests: <n> (<m> on <lib>): #…, #…     commits: <n>     reviews: <n>     comments: <n>
default conditions: 3 merged PRs <met/not>; technical <…>; outreach <…>; self-assessment <…>; plan <…>; recommendation <…>
links checked: <each, and what it is>      to read yourself: <links>
```

Counts are facts with links; the sentence after them is yours and says what it rests on. Never state that someone should or
should not be a maintainer: the decision is the repository maintainer's, on the application issue.
