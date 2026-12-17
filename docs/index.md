---
title: Documentation
---

# AutoGitPull

Keep a folder of Git checkouts up to date from the terminal UI or the command line.

<div class="terminal-example" role="group" aria-label="Illustrative AutoGitPull terminal output">
  <div class="terminal-label">AutoGitPull TUI <span>Example</span></div>
  <div>Monitoring: <span class="terminal-path">/home/user/repos</span></div>
  <div>Repos: 3/3</div>
  <div>Interval: 30s <span class="terminal-muted">(Ctrl+C to exit)</span></div>
  <div>Status: <span class="terminal-idle">Idle</span> <span class="terminal-muted">- Next scan in 30s</span></div>
</div>

- [User guide](usage.md): start with a check, then configure a schedule.
- [CLI reference](cli_options.md): options, defaults and configuration.
- [Themes](themes.md): customize the terminal UI.
- [Comparison](comparison.md): compare folder-based updates with other Git workflows.
- [Developer guide](development.md): build from source and run the tests.

> **Using the v0.1.0 preview?** Use check-only mode. The released preview predates
> the fast-forward safety check and can move a clean branch off local-only commits.
> For scheduled updates, build current main or use a build verified to contain the fix.

```sh
autogitpull "/path/to/repos" --cli --single-run --check-only
```

[Source repository](https://github.com/supermarsx/autogitpull) · [Release history](https://github.com/supermarsx/autogitpull/releases)
