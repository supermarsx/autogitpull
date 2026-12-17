---
title: Compare update tools
---

# Compare update tools

## Feature matrix

✅ Built in · ◐ Partial or configured separately · ❌ Not built in

| Capability | AutoGitPull (current main) | [repo-fresh](https://github.com/matt-lee-ltd/repo-fresh) | [myrepos (mr)](https://myrepos.branchable.com/) | [Manual Git](https://git-scm.com/docs/git-pull) |
| --- | --- | --- | --- | --- |
| Discover existing checkouts under a folder | ✅ Optional recursive scan | ❌ Register each path | ❌ Register or configure checkouts | ❌ Pick the checkout yourself |
| Unattended refresh | ✅ Repeating scan | ✅ macOS LaunchAgent | ◐ Use your own scheduler | ◐ Use your own scheduler or script |
| Skip dirty trees and only fast-forward | ✅ Ordinary updates on fixed builds | ✅ Always; no force mode | ◐ Configure the update command and dirty-tree check | ◐ Check status, then use `git pull --ff-only` |
| Inspect without advancing the branch | ✅ `--check-only`; may fetch | ✅ `repo-fresh list`; shows locally known ahead/behind | ✅ `mr status`; depends on VCS | ✅ Fetch and inspect tracking refs separately |
| Live multi-repo terminal UI | ✅ | ❌ Command output and logs | ❌ Command output | ❌ |
| Run arbitrary commands across repos | ❌ Focused on updates | ❌ Focused on updates | ✅ Custom actions for multiple VCSs | ◐ Write a wrapper script |

## Which should I use?

- **AutoGitPull** for a directory of existing Git checkouts and a live terminal dashboard. Use a fixed build before scheduling updates.
- **repo-fresh** for a small, explicitly registered set of repos or worktrees on macOS, with a deliberately strict fast-forward-only contract.
- **myrepos** for running configured commands across a registered fleet, including repositories that do not use Git.
- **Manual Git** for one-off changes or when you want to inspect and decide branch by branch. `--ff-only` is not a dirty-worktree check.

## Release caveat

The [v0.1.0 preview](https://github.com/supermarsx/autogitpull/releases/tag/v0.1.0) predates AutoGitPull’s fast-forward safety check. Use that preview only with `--check-only`. See [before automating a pull](usage.md#before-automating-a-pull).
