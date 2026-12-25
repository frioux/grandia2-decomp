#!/bin/sh
# Download the EE GCC builds the game needs (and, with --all, the other
# candidates for probing) from decomp.me's compiler archive.
set -e
dir=$(cd "$(dirname "$0")" && pwd)/compilers
mkdir -p "$dir"
base=https://github.com/decompme/compilers/releases/download/compilers
want="ee-gcc2.9-991111.tar.xz ee-gcc2.96.tar.xz"
if [ "$1" = --all ]; then
    want="$want ee-gcc2.9-990721.tar.xz ee-gcc2.9-991111a.tar.xz ee-gcc2.9-991111-01.tar.xz
          ee-gcc2.95.2-273a.tar.gz ee-gcc2.95.3-114.tar.gz ee-gcc2.95.3-136.tar.gz"
fi
for c in $want; do
    name=${c%.tar.*}
    [ -e "$dir/$name/.complete" ] && continue
    mkdir -p "$dir/$name"
    curl -sSfL --retry 3 "$base/$c" -o "$dir/$c"
    tar -xf "$dir/$c" -C "$dir/$name"
    : > "$dir/$c"
    touch "$dir/$name/.complete"
done
