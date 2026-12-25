#!/bin/sh
# One round of the sweep, from your checkout: sweep, put the matches in src/,
# prove them with make check. Then look at `git diff --stat` and commit.
#   tools/fast/round.sh <binary> [minutes] [sweep and --skip options...]
# e.g. tools/fast/round.sh field 25 --skip 191000:199200
# REMOTE and REMOTE_DIR as in tools/remote.sh.
set -e
cd "$(dirname "$0")/../.."
binary=$1
[ -n "$binary" ] || { sed -n '2,7p' "$0" >&2; exit 2; }
minutes=${2:-25}
shift $(($# > 1 ? 2 : 1))

# add_wins.py takes only the ranges
skips=
previous=
for a in "$@"; do
    [ "$previous" != --skip ] || skips="$skips --skip $a"
    previous=$a
done

tools/remote.sh make -j8 check
tools/fast/sweep.py "$binary" --minutes "$minutes" "$@"
# shellcheck disable=SC2086
tools/remote.sh python3 tools/fast/add_wins.py "$binary" $skips
# what matched may be a copy of functions still unwritten (needs a built tree)
tools/remote.sh make -j8 check
tools/fast/twins.py "$binary"
# shellcheck disable=SC2086
tools/remote.sh python3 tools/fast/add_wins.py "$binary" --dir "build/twins/$binary" $skips
tools/remote.sh make -j8 check
