<img width="128" height="128" alt="icon_128" style="text-align:center" src="https://github.com/user-attachments/assets/6ed0496b-665d-403f-a50c-9c3fe725facd" />

# autogitpull

`autogitpull` scans a directory of Git repositories, pulls updates on a schedule
and shows progress either in an interactive TUI or with plain console output.

<img width="625" height="646" alt="image" src="https://github.com/user-attachments/assets/678db386-a9b8-4e39-9ae5-ef1ea762ae7d" />

[Download the latest release](https://github.com/supermarsx/autogitpull/releases/latest) · [Rolling builds](https://github.com/supermarsx/autogitpull/releases?q=rolling-v&expanded=true) · [CI](https://github.com/supermarsx/autogitpull/actions)
[![Downloads](https://img.shields.io/github/downloads/supermarsx/autogitpull/total)](https://github.com/supermarsx/autogitpull/releases)

## Quick start

Download the binary for Windows, macOS, or Linux (x64 or ARM64). Use its actual filename, or rename it to `autogitpull` (`autogitpull.exe` on Windows). The examples assume it is on your PATH. Git must also be on PATH.

```sh
# Check once without merging or resetting the working tree
autogitpull "/path/to/repos" --cli --single-run --check-only

# Watch and update from the terminal UI
autogitpull "/path/to/repos"
```

Dirty repositories are skipped by default. **`--force-pull` discards uncommitted changes.** Only use it where local work is disposable. [Read the safety notes](docs/usage.md#before-automating-a-pull) before setting an explicit target ref on a repository with local commits.

## Documentation

- [User guide](docs/usage.md): configuration, repository rules, daemon mode, and usage examples
- [CLI reference](docs/cli_options.md): flags and defaults
- [Themes](docs/themes.md): TUI customization
- [Developer guide](docs/development.md): dependencies, builds, tests, and versioning

## Related projects

Shout-out to [repo-fresh](https://github.com/matt-lee-ltd/repo-fresh/blob/main/README.md#L107-L109) for mentioning autogitpull in its prior-art roundup. Check it out if you want a fast-forward-only scheduled Git refresher for macOS.

## License

[MIT](license.md). See [third-party licenses](licenses/).
