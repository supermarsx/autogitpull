#!/usr/bin/env bash
set -euo pipefail
bin="$PWD/build/autogitpull"
bench="$(mktemp -d)"
trap 'rm -rf -- "$bench"' EXIT
export HOME="$bench/home" XDG_CONFIG_HOME="$bench/home/.config"
mkdir -p "$HOME" "$bench/repos" "$bench/fetch-repos"
git init -q --initial-branch=main --template= "$bench/seed"
echo baseline > "$bench/seed/payload.txt"
git -C "$bench/seed" add payload.txt
git -C "$bench/seed" -c user.name=Fixture -c user.email=fixture@example.invalid commit -qm base
git clone -q --bare "$bench/seed" "$bench/origin.git"
oid="$(git -C "$bench/seed" rev-parse HEAD)"
python3 - "$bench" "$oid" <<'PY'
from pathlib import Path
import sys
root, oid = Path(sys.argv[1]), sys.argv[2]
for folder, count in (("repos", 25000), ("fetch-repos", 1000)):
    for i in range(count):
        r = root / folder / f"repo-{i:05d}"
        g = r / ".git"
        (g / "refs/heads").mkdir(parents=True)
        (g / "objects/info").mkdir(parents=True)
        (g / "HEAD").write_text("ref: refs/heads/main\n")
        (g / "refs/heads/main").write_text(oid+"\n")
        (g / "objects/info/alternates").write_text(str(root / "origin.git/objects") + "\n")
        (g / "config").write_text('[core]\nrepositoryformatversion = 0\nbare = false\n[remote "origin"]\nurl = file://' + str(root / "origin.git") + '\nfetch = +refs/heads/*:refs/remotes/origin/*\n')
        (r / "payload.txt").write_text("baseline\n")
    assert len(list((root/folder).iterdir())) == count
    print(f"Generated {count} disposable checkout fixtures under {folder}")
PY
for repo in "$bench/repos/repo-00000" "$bench/repos/repo-12499" "$bench/repos/repo-24999" "$bench/fetch-repos/repo-00999"; do
  test "$(git -C "$repo" rev-parse HEAD)" = "$oid"
  git -C "$repo" cat-file -e HEAD^{commit}
done
cd "$bench"
run() {
  local name="$1" dir="$2"
  shift 2
  timeout 600 "$bin" "$dir" --cli --single-run --check-only --include-private --no-cpu-tracker --no-mem-tracker --no-thread-tracker --concurrency 4 --log-file "$bench/$name.log" --log-level debug --max-log-size 100000000 "$@" > "$name.out"
}
run flat "$bench/repos" --no-hash-check
run recursive "$bench/repos" --no-hash-check --recursive
run fetched "$bench/fetch-repos"
mkdir -p "$bench/edge/keep" "$bench/edge/ignored"
git clone -q "$bench/origin.git" "$bench/edge/host"
git -C "$bench/edge/host" worktree add -q -b fixture-linked "$bench/edge/host/linked"
git clone -q "$bench/origin.git" "$bench/edge/keep/nested"
git clone -q "$bench/origin.git" "$bench/edge/ignored/nested"
ln -s "$bench/edge/host/.git" "$bench/edge/metadata-alias"
run edge "$bench/edge" --no-hash-check --recursive --ignore "$bench/edge/ignored"
python3 - "$bench" "$oid" <<'PY'
from collections import Counter
from pathlib import Path
import re, sys
root, oid = Path(sys.argv[1]), sys.argv[2]
for name, folder, count, status in (
    ("flat", "repos", 25000, "Update possible"),
    ("recursive", "repos", 25000, "Update possible"),
    ("fetched", "fetch-repos", 1000, "Up to date"),
    ("edge", "edge", None, "Update possible"),
):
    log = (root / f"{name}.log").read_text().splitlines()
    completed = Counter()
    started = Counter()
    for line in log:
        m = re.search(r"Checking repo (/.+)$", line)
        if m:
            started[m[1]] += 1
        m = re.search(rf"({re.escape(str(root / folder))}/.+) -> {status}$", line)
        if m:
            completed[m[1]] += 1
    expected = Counter(str(root / folder / f"repo-{i:05d}") for i in range(count or 0))
    if name == "edge":
        expected = Counter(str(root / folder / p) for p in ("host", "host/linked", "keep/nested"))
        assert not any("/.git" in p or "/ignored" in p for p in started), list(started)
        assert not (expected - started), list((expected-started).items())[:12]
    else:
        assert started == expected, (name, len(started), list((expected-started).items())[:12], list((started-expected).items())[:12])
    assert completed == expected, (name, len(completed), list((expected-completed).items())[:12], list((completed-expected).items())[:12], log[:10])
    print(f"{name}: all {len(expected)} checkouts processed exactly once")
for p in (root / "fetch-repos").iterdir():
    assert (p / ".git/refs/remotes/origin/main").read_text().strip() == oid, p
for p in (root / "repos").iterdir():
    assert not (p / ".git/refs/remotes").exists(), p
print("Fetch assertions passed for all 26,000 checkouts")
PY
