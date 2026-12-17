#!/usr/bin/env bash
set -euo pipefail
bin="$PWD/build/autogitpull"
bench="$(mktemp -d)"
trap 'rm -rf -- "$bench"' EXIT
export HOME="$bench/home" XDG_CONFIG_HOME="$bench/home/.config"
mkdir -p "$HOME" "$bench/flat" "$bench/recursive/group" "$bench/ordinary" "$bench/invalid"
host="$bench/ordinary/clone"
git init -q --initial-branch=main --template= "$host"
echo baseline > "$host/payload.txt"
git -C "$host" add payload.txt
git -C "$host" -c user.name=Fixture -c user.email=fixture@example.invalid commit -qm base
git clone -q --bare "$host" "$bench/origin.git"
git -C "$host" remote add origin "file://$bench/origin.git"
git -C "$host" worktree add -q -b flat "$bench/flat/checkout"
git -C "$host" worktree add -q -b nested "$bench/recursive/group/checkout"
git -C "$host" worktree add -q -b stale "$bench/invalid/stale"
rm -rf -- "$host/.git/worktrees/stale"
mkdir "$bench/invalid/malformed"
printf 'not a gitdir\n' > "$bench/invalid/malformed/.git"
git -C "$host" -c protocol.file.allow=always submodule add -q "$bench/origin.git" sub
cd "$bench"
run() {
  local name="$1" dir="$2"
  shift 2
  echo "CLI case: $name"
  timeout 60 "$bin" "$dir" --cli --single-run --include-private --no-hash-check --no-cpu-tracker --no-mem-tracker --no-thread-tracker --log-file "$bench/$name.log" --log-level debug "$@" > "$name.out" || { status=$?; cat "$name.out" "$bench/$name.log"; return "$status"; }
}
run flat "$bench/flat" --check-only
run nested "$bench/recursive" --check-only --recursive
run ordinary "$bench/ordinary" --check-only --recursive
run invalid "$bench/invalid" --check-only
run unattended "$bench/flat"
grep -F "$bench/flat/checkout -> Update possible" flat.log
grep -F "$bench/recursive/group/checkout -> Update possible" nested.log
grep -F "$host -> Update possible" ordinary.log
grep -F "$host/sub tagged: not a git repo" ordinary.log
grep -F 'No valid repositories found' invalid.out
grep -F 'No valid repositories found' unattended.out
