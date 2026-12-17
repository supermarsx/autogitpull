# User guide

## Before automating a pull

Start with `--check-only` on a folder of repositories you own. It may fetch and update remote-tracking refs, but does not merge or reset your working tree. A clean working tree is not a backup: commits can still exist only on your local branch. Do not configure `pull-ref` or reset options on a branch with unpushed work you need to keep.

## Usage

`autogitpull <root-folder> [--include-private] [--show-skipped] [--show-notgit] [--show-version] [--version] [--interval <N[s|m|h|d|w|M|Y]>] [--refresh-rate <ms|s|m>] [--cpu-poll <N[s|m|h|d|w|M|Y]>] [--mem-poll <N[s|m|h|d|w|M|Y]>] [--thread-poll <N[s|m|h|d|w|M|Y]>] [--log-dir <path>] [--log-file <path>] [--max-log-size <bytes>] [--include-dir <dir>] [--ignore <dir>] [--recursive] [--max-depth <n>] [--log-level <level>] [--verbose] [--concurrency <n>] [--threads <n>] [--single-thread] [--max-threads <n>] [--cpu-percent <n.n>] [--cpu-cores <mask>] [--mem-limit <M/G>] [--check-only] [--no-hash-check] [--no-cpu-tracker] [--no-mem-tracker] [--no-thread-tracker] [--net-tracker] [--download-limit <KB/MB>] [--upload-limit <KB/MB>] [--disk-limit <KB/MB>] [--total-traffic-limit <KB/MB/GB>] [--cli] [--single-run] [--silent] [--force-pull] [--remove-lock] [--hard-reset] [--confirm-reset] [--confirm-alert] [--sudo-su] [--debug-memory] [--dump-state] [--dump-large <n>] [--attach <name>] [--background <name>] [--reattach <name>] [--persist[=name]] [--help]`

### TLDR usage tips

- For minimum memory footprint use `--single-thread`, trade off on performance/speed.
- To override and discard local changes every time, use `--force-pull`; uncommitted work is erased as repositories reset to remote.
- To only sync the latest repos you're working on use `--updated-since` 6h, to only sync repos updated in the last 6 hours.
- To only show dates from repos that have been synced during the current session use `--session-dates-only`.

Repositories with uncommitted changes are skipped by default to avoid losing work. Use `--force-pull` (alias: `--discard-dirty`) to reset such repositories to the remote state, permanently deleting their uncommitted changes.

### Usage options

Most options have single-letter shorthands. Run `autogitpull --help` for a complete list.
The full catalogue of flags with their default values is documented in
[`docs/cli_options.md`](cli_options.md).

#### Basics
- `--include-private` (`-p`) – Include private repositories.
- `--root` (`-o`) `<path>` – Root folder of repositories.
- `--interval` (`-i`) `<N[s|m|h|d|w|M|Y]>` – Delay between scans.
- `--refresh-rate` (`-r`) `<ms|s|m>` – TUI refresh rate.
- `--recursive` (`-e`) – Scan subdirectories recursively.
- `--max-depth` (`-D`) `<n>` – Limit recursive scan depth.
- `--include-dir` `<dir>` – Additional directory to scan (repeatable).
- `--ignore` (`-I`) `<dir>` – Directory to ignore (repeatable).
- `--single-run` (`-u`) – Run a single scan cycle and exit.
- `--single-repo` (`-S`) – Only monitor the specified root repo.
- `--rescan-new` (`-w`) `<min>` – Rescan for new repos periodically.
- `--wait-empty` (`-W`) `[n]` – Keep retrying when no repos are found, up to an optional limit.
- `--dont-skip-timeouts` – Retry repositories that timeout.
- `--keep-first-valid` – Keep valid repos from the first scan even if missing.
- `--updated-since` `<N[m|h|d|w|M|Y]>` – Only sync repos updated recently.
- `--help` (`-h`) – Show this message.

#### Display
- `--show-skipped` (`-k`) – Show skipped repositories.
- `--show-notgit` – Show non-git directories.
- `--show-version` (`-v`) – Display program version in TUI.
- `--version` (`-V`) – Print program version and exit.
- `--show-runtime` – Display elapsed runtime.
- `--show-repo-count` (`-Z`) – Display number of repositories.
- `--show-commit-date` (`-T`) – Display last commit time.
- `--show-commit-author` (`-U`) – Display last commit author.
- `--show-pull-author` – Show author when pull succeeds.
- `--session-dates-only` – Only show dates for repos pulled this session.
- `--hide-date-time` – Hide date/time line in TUI.
- `--hide-header` (`-H`) – Hide status header.
- `--row-order` `<mode>` – Row ordering (alpha/reverse).
- `--color` `<ansi>` – Override status color.
- `--no-colors` (`-C`) – Disable ANSI colors.
- `--censor-names` – Mask repository names in output.
- `--censor-char` `<ch>` – Character used for masking.

#### Config
- `--auto-config` – Auto detect YAML or JSON config.
- `--auto-reload-config` – Reload config when the file changes (disabled by default).
- `--rerun-last` – Reuse args from `.autogitpull.config`.
- `--save-args` – Save args to config file.
- `--enable-history[=<file>]` – Enable command history (default `.autogitpull.config`).
- `--config-yaml` (`-y`) `<file>` – Load options from YAML file.
- `--config-json` (`-j`) `<file>` – Load options from JSON file.

#### Authentication
- `--credential-file` `<file>` – Read username and password from file.
- `--ssh-public-key` `<file>` – Path to SSH public key.
- `--ssh-private-key` `<file>` – Path to SSH private key.

#### Process
- `--cli` (`-c`) – Use console output.
- `--silent` (`-s`) – Disable console output.
- `--attach` (`-A`) `<name>` – Attach to daemon and show status.
- `--background` (`-b`) `<name>` – Run in background with attach name.
- `--reattach` (`-B`) `<name>` – Reattach to background process.
- `--persist` (`-P`) `[name]` – Keep running after exit; optional run name.
- `--respawn-limit` `<n[,min]>` – Respawn limit within minutes.
- `--max-runtime` `<N[s|m|h|d|w|M|Y]>` – Exit after given runtime.
- `--pull-timeout` (`-O`) `<N[s|m|h|d|w|M|Y]>` – Network operation timeout.
- `--exit-on-timeout` – Terminate worker if a poll exceeds the timeout.
- `--print-skipped` – Print skipped repositories once.
- `--keep-first` – Keep repositories validated on the first scan.

#### Daemon management
On macOS and Linux, `autogitpull` can run as a background service via
`launchd` or `systemd`:

- `--install-daemon` – install the service unit.
- `--uninstall-daemon` – remove the service unit.
- `--start-daemon` / `--stop-daemon` – control the service.
- `--daemon-status` – check whether it is installed and running.

#### Logging
- `--log-dir` (`-d`) `<path>` – Directory for pull logs.
- `--log-file` (`-l`) `<path>` – File for general logs.
- `--max-log-size` `<bytes>` – Rotate `--log-file` when over this size.
- `--log-level` (`-L`) `<level>` – Set log verbosity.
- `--verbose` (`-g`) – Shortcut for DEBUG logging.
- `--debug-memory` (`-m`) – Log memory usage each scan.
- `--dump-state` – Dump container state when large.
- `--dump-large` `<n>` – Dump threshold for `--dump-state`.
- `--syslog` – Log to syslog.
- `--syslog-facility` `<n>` – Syslog facility.

#### Concurrency
- `--concurrency` (`-n`) `<n>` – Number of worker threads.
- `--threads` (`-t`) `<n>` – Alias for `--concurrency`.
- `--single-thread` (`-q`) – Run using a single worker thread.
- `--max-threads` (`-M`) `<n>` – Cap the scanning worker threads.

#### Resource limits
- `--cpu-percent` (`-E`) `<n.n>` – Approximate CPU usage limit.
- `--cpu-cores` `<mask>` – Set CPU affinity mask.
- `--mem-limit` (`-Y`) `<M/G>` – Abort if memory exceeds this amount.
- `--download-limit` `<KB/MB>` – Limit total download rate.
- `--upload-limit` `<KB/MB>` – Limit total upload rate.
- `--disk-limit` `<KB/MB>` – Limit disk throughput.
- `--total-traffic-limit` `<KB/MB/GB>` – Stop after transferring this much data.

#### Tracking
- `--cpu-poll` `<N[s|m|h|d|w|M|Y]>` – CPU polling interval.
- `--mem-poll` `<N[s|m|h|d|w|M|Y]>` – Memory polling interval.
- `--thread-poll` `<N[s|m|h|d|w|M|Y]>` – Thread count interval.
- `--no-cpu-tracker` (`-X`) – Disable CPU usage tracker.
- `--no-mem-tracker` – Disable memory usage tracker.
- `--no-thread-tracker` – Disable thread tracker.
- `--net-tracker` – Track network usage.
- `--vmem` – Show virtual memory usage.

#### Actions
- `--check-only` (`-x`) – Only check for updates.
- `--no-hash-check` (`-N`) – Always pull without hash check.
- `--force-pull` (`-f`) – Reset repos to remote state, losing uncommitted changes and untracked files.
- `--discard-dirty` – Alias for `--force-pull`; same data loss.
- `--install-daemon` – Install background daemon.
- `--uninstall-daemon` – Uninstall background daemon.
- `--daemon-config` `<file>` – Config file for daemon install.
- `--install-service` – Install system service.
- `--uninstall-service` – Uninstall system service.
- `--start-service` – Start installed service.
- `--stop-service` – Stop installed service.
- `--force-stop-service` – Force stop service.
- `--restart-service` – Restart service.
- `--force-restart-service` – Force restart service.
- `--service-status` – Check if the service exists and is running.
- `--start-daemon` – Start daemon unit.
- `--stop-daemon` – Stop daemon unit.
- `--force-stop-daemon` – Force stop daemon.
- `--restart-daemon` – Restart daemon unit.
- `--force-restart-daemon` – Force restart daemon.
- `--daemon-status` – Check if the daemon exists and is running.
- `--service-config` `<file>` – Config file for service install.
- `--remove-lock` (`-R`) – Remove directory lock file and exit.
- `--kill-all` – Terminate running instance and exit.
- `--list-services` – List installed service units.
- `--list-daemons` – Alias for `--list-services`.
- `--ignore-lock` – Don't create or check lock file.
- `--hard-reset` – Remove autogitpull logs, configs, and lock files (cannot be undone).
- `--confirm-reset` – Confirm `--hard-reset`.
- `--confirm-alert` – Confirm unsafe interval or force pull.
- `--sudo-su` – Suppress confirmation alerts.


By default, repositories whose `origin` remote does not point to GitHub or require authentication are skipped during scanning. Use `--include-private` to include them. Skipped repositories are hidden from the TUI unless `--show-skipped` is also provided.

Provide `--log-dir <path>` to store pull logs for each repository. After every pull operation the log is written to a timestamped file inside this directory and its location is shown in the TUI. Use `--log-file <path>` to append high level messages to the given file.

### Persistent mode

Run with `--persist` to automatically restart `autogitpull` whenever the main
worker exits. This keeps the application alive if it is terminated while the
computer is under heavy load or resumes from sleep or hibernation. Unhandled
errors from the worker are caught and logged so the monitor can restart the
process cleanly. Optionally specify a name like `--persist=myrun` to tag the
instance. The `--respawn-limit` option controls how many restarts are allowed
within a time window (set it to `0` for no limit).

### YAML configuration

Frequently used options can be stored in a YAML file and loaded with `--config-yaml <file>`.
Keys match the long option names without the leading dashes. Boolean flags should be set to `true` or `false`.
Arguments provided on the command line override values from the YAML file. See `examples/example-config.yaml` and `examples/example-config.json` for complete examples.

### JSON configuration

Settings can also be provided in JSON format and loaded with `--config-json <file>`.
The keys mirror the long command line options without the leading dashes. Values from the command line override those from the JSON file. See `examples/example-config.json` for a complete example.

### Per-repository settings

Configuration files may include a `repositories` section that maps repository paths to option overrides. Keys inside each repository entry correspond to long command line options without the leading dashes. The old format that places repository paths at the top level is still supported.

YAML example:

```yaml
root: /home/user/repos
repositories:
  /home/user/repos/foo:
    force-pull: true
    download-limit: 100
```

JSON example:

```json
{
  "root": "/home/user/repos",
  "repositories": {
    "/home/user/repos/foo": {
      "force-pull": true,
      "download-limit": 100
    }
  }
}
```

