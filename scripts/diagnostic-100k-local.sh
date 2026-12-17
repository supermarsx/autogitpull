#!/usr/bin/env bash
set -euo pipefail
baseline="$1"
candidate="$2"
bin=""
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
for folder, count in (("repos", 100000), ("fetch-repos", 1000)):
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
for repo in "$bench/repos/repo-00000" "$bench/repos/repo-12499" "$bench/repos/repo-99999" "$bench/fetch-repos/repo-00999"; do
  test "$(git -C "$repo" rev-parse HEAD)" = "$oid"
  git -C "$repo" cat-file -e HEAD^{commit}
done
cd "$bench"
measure() {
  local name="$1" root="$2"
  shift 2
  echo "BEGIN $name"
  /usr/bin/time -f 'elapsed=%e user=%U system=%S peak_rss_kb=%M exit=%x' timeout 600 "$bin" "$root" --cli --single-run --check-only --include-private --no-cpu-tracker --no-mem-tracker --no-thread-tracker "$@" > "$name.out"
  if grep -F 'No valid repositories' "$name.out"; then
    echo "CLI failed to recognize fixture repos"; exit 1
  fi
  sed -n '1,4p' "$name.out"
  echo "END $name"
}
for trial in 1 2 3; do
  if (( trial % 2 )); then order=(baseline candidate); else order=(candidate baseline); fi
  for variant in "${order[@]}"; do
    bin="${!variant}"
    measure "$variant-flat-$trial" "$bench/repos" --no-hash-check --concurrency 4
    measure "$variant-recursive-$trial" "$bench/repos" --no-hash-check --recursive --concurrency 4
  done
done
bin="$candidate"
measure "candidate-1k-file-remote-fetch" "$bench/fetch-repos" --concurrency 4
for d in "$bench/repos/repo-99999" "$bench/fetch-repos/repo-00999"; do test "$(git -C "$d" rev-parse HEAD)" = "$oid"; done
test -f "$bench/fetch-repos/repo-00999/.git/refs/remotes/origin/main"

# Untimed exact accounting, so diagnostic log bytes do not skew the A/B.
for mode in flat recursive; do
  args=()
  if [[ "$mode" == recursive ]]; then args=(--recursive); fi
  timeout 900 "$candidate" "$bench/repos" --cli --single-run --check-only --include-private --no-cpu-tracker --no-mem-tracker --no-thread-tracker --no-hash-check --concurrency 4 --log-file "$bench/$mode.log" --log-level debug --max-log-size 250000000 "${args[@]}" > /dev/null
done
python3 - "$bench" "$oid" <<'PY100'
from collections import Counter
from pathlib import Path
import re, sys
root, oid = Path(sys.argv[1]), sys.argv[2]
expected = Counter(str(root / "repos" / f"repo-{i:05d}") for i in range(100000))
for mode in ("flat", "recursive"):
    started, completed = Counter(), Counter()
    with (root / f"{mode}.log").open() as log:
        for line in log:
            line = line.rstrip()
            m = re.search(r"Checking repo (/.+)$", line)
            if m:
                started[m[1]] += 1
            m = re.search(rf"({re.escape(str(root / 'repos'))}/.+) -> Update possible$", line)
            if m:
                completed[m[1]] += 1
    assert started == expected, (mode, len(started), list((expected-started).items())[:12])
    assert completed == expected, (mode, len(completed), list((expected-completed).items())[:12])
    print(f"{mode}: all 100000 checkouts started and completed exactly once")
for p in (root / "fetch-repos").iterdir():
    assert (p / ".git/refs/remotes/origin/main").read_text().strip() == oid, p
for p in (root / "repos").iterdir():
    assert not (p / ".git/refs/remotes").exists(), p
print("Fetch verified for all 1000 file-remote checkouts, and no fetch in 100000 scan-only checkouts")
PY100
