#!/bin/sh
# Run a command in the build container, with the repository mounted.
#   tools/docker.sh make check
# DISC, if set, is mounted read-only and passed through (for `make setup`).
set -e
repo=$(cd "$(dirname "$0")/.." && pwd)
engine=${CONTAINER_ENGINE:-$(command -v podman || command -v docker)}
image=grandia2-build
tag=$(cksum "$repo/Dockerfile" | cut -d' ' -f1)
if ! "$engine" image inspect "$image:$tag" >/dev/null 2>&1; then
    "$engine" build --platform=linux/amd64 -t "$image:$tag" - < "$repo/Dockerfile"
fi
[ $# -gt 0 ] || set -- bash
if [ -n "$DISC" ]; then
    disc=$(cd "$DISC" && pwd)
    exec "$engine" run --rm --security-opt label=disable -v "$repo:/grandia2" \
        -v "$disc:/disc:ro" -e DISC=/disc "$image:$tag" "$@"
fi
exec "$engine" run --rm --security-opt label=disable -v "$repo:/grandia2" "$image:$tag" "$@"
