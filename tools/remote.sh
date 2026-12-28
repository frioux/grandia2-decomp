#!/bin/sh
# Copy the repository to a Linux build machine and run a command there in the
# build container.
#   tools/remote.sh make -j16 check
#   tools/remote.sh --host make iso     (on the machine itself, not the
#                                        container: disc images, emulator)
# REMOTE      ssh host (default nobara-pc)
# REMOTE_DIR  directory there, relative to $HOME. Default: grandia2/work/repo
#             for the checkout named grandia2-decomp, else
#             grandia2/work/<the checkout's name>, so two checkouts never
#             copy over each other
# REMOTE_DISC the extracted disc there (default grandia2/disc)
# Game data and build output stay on the build machine.
set -e
repo=$(cd "$(dirname "$0")/.." && pwd)
host=${REMOTE:-nobara-pc}
name=$(basename "$repo")
[ "$name" = grandia2-decomp ] && name=repo
dir=${REMOTE_DIR:-grandia2/work/$name}
disc=${REMOTE_DISC:-grandia2/disc}
ssh "$host" "mkdir -p '$dir'"
# excluded paths are also protected from --delete
rsync -a --delete --exclude=.git --exclude=/disc --exclude=/iso --exclude=/asm \
    --exclude=/assets --exclude=/build --exclude=/linker_scripts \
    --exclude=/include/include_asm.h --exclude=/include/labels.inc --exclude=/include/macro.inc \
    --exclude=/tools/compilers --exclude=__pycache__ \
    --exclude=.splache "$repo/" "$host:$dir/"
[ $# -gt 0 ] || exit 0
onhost=
if [ "$1" = --host ]; then
    onhost=1
    shift
fi
args=
for a in "$@"; do
    args="$args '$(printf %s "$a" | sed "s/'/'\\\\''/g")'"
done
sources() { (cd "$repo" && find src -name '*.c' -exec cksum {} + | sort -k3); }
pushed=$(sources)
status=0
if [ -n "$onhost" ]; then
    ssh "$host" "cd '$dir' && $args" || status=$?
else
    ssh "$host" "cd '$dir' && DISC=\"\$HOME/$disc\" tools/docker.sh $args" || status=$?
fi
# bring back what tools write there (decomp.py add, trivial.py), unless it was
# changed here meanwhile
rsync -au "$host:$dir/config/" "$repo/config/"
rsync -au "$host:$dir/src/" "$repo/src/"
# and drop what was deleted there (decomp.py remove), if it is as it was sent
remote=$(ssh "$host" "cd '$dir' && find src -name '*.c'")
# (only the files gone there are looped over; a process per source file is slow)
printf '%s\n' "$pushed" | THERE="$remote" awk 'BEGIN {
        n = split(ENVIRON["THERE"], a, "\n"); for (i = 1; i <= n; i++) there[a[i]] = 1
    } NF == 3 && !($3 in there)' | while read -r sum size file; do
    if [ "$(cd "$repo" && cksum "$file" 2>/dev/null)" = "$sum $size $file" ]; then
        rm "$repo/$file"
    fi
done
exit $status
