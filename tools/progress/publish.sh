#!/bin/sh
# Measure the build and publish the status page to the gh-pages branch.
# Run it on a machine that can push to origin (`make progress-publish`).
# The build runs through tools/remote.sh; set LOCAL_BUILD=1 to build here
# with tools/docker.sh instead. Only build/progress.json comes back.
set -e
repo=$(cd "$(dirname "$0")/../.." && pwd)
cd "$repo"
mkdir -p build
if [ -n "$LOCAL_BUILD" ]; then
    tools/docker.sh make progress
else
    tools/remote.sh make progress
    name=$(basename "$repo")
    [ "$name" = grandia2-decomp ] && name=repo
    scp -q "${REMOTE:-nobara-pc}:${REMOTE_DIR:-grandia2/work/$name}/build/progress.json" build/progress.json
fi
# stamp the newest commit that is on origin/main, so the page's links resolve
git fetch -q origin
commit=$(git merge-base HEAD origin/main)
site=$repo/build/gh-pages
url=$(git remote get-url origin)
if [ ! -d "$site/.git" ]; then
    if git ls-remote --exit-code -q "$url" refs/heads/gh-pages >/dev/null; then
        git clone -q --branch gh-pages --single-branch "$url" "$site"
    else
        git init -q "$site"
        git -C "$site" checkout -q --orphan gh-pages
        git -C "$site" remote add origin "$url"
    fi
else
    git -C "$site" pull -q --rebase origin gh-pages
fi
python3 tools/progress/render.py build/progress.json "$site" "$commit"
git -C "$site" add index.html history.json progress.json .nojekyll
if ! git -C "$site" diff --cached --quiet; then
    git -C "$site" commit -q -m "progress: $(git rev-parse --short "$commit")"
    git -C "$site" push -q origin gh-pages
fi
echo "Published: https://frioux.github.io/grandia2-decomp/"
