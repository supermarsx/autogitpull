---
title: Documentation
---

# AutoGitPull

Keep a folder of Git checkouts up to date from the terminal UI or the command line.

- [User guide](usage.md): start with a check, then configure a schedule.
- [CLI reference](cli_options.md): options, defaults and configuration.
- [Themes](themes.md): customize the terminal UI.
- [Developer guide](development.md): build from source and run the tests.

> **Using the v0.1.0 preview?** Use check-only mode. The released preview predates
> the fast-forward safety check and can move a clean branch off local-only commits.
> For scheduled updates, build current main or use a build verified to contain the fix.

```sh
autogitpull "/path/to/repos" --cli --single-run --check-only
```

[Source repository](https://github.com/supermarsx/autogitpull) · [Release history](https://github.com/supermarsx/autogitpull/releases)
