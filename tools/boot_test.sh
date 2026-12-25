#!/bin/sh
# Boot a disc image off screen and check it reaches what the steps ask for
# (tools/boot_test.py --help). Runs on the build machine itself:
#   tools/remote.sh --host tools/boot_test.sh iso/grandia2.iso
exec python3 "$(dirname "$0")/boot_test.py" "$@"
