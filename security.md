# Security policy

Security fixes target the latest stable release and current `main`. Older releases are not routinely patched. [v0.1.0 has a known local-commit safety issue](readme.md): use `--check-only` if you must run it. Do not retry destructive behavior to confirm a report.

## Report privately

1. Open [Security Advisories](https://github.com/supermarsx/autogitpull/security/advisories) and choose **Report a vulnerability**, if available.
2. If the private reporting button is unavailable, [open an issue](https://github.com/supermarsx/autogitpull/issues/new) asking `@supermarsx` how to reach them privately. Give no technical details or attachments in public.

In private, include the version or commit, operating system, install source, relevant command/configuration, and the likely impact. Use disposable test repositories and synthetic data where possible. Remove credentials, tokens, private URLs, usernames, and sensitive paths from any logs. Don't share private repository contents or Git credential traces.

Report problems involving repository or working-tree integrity, credential handling, unsafe configuration processing, or project-controlled downloads. Ordinary support questions belong in [Issues](https://github.com/supermarsx/autogitpull/issues). This is a small project: no guaranteed response time or bounty. Please allow time for coordinated disclosure.
