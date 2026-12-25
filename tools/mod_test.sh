#!/bin/sh
# Boot-test a mod on the build machine: tools/mod_test.sh MOD_VOICE_HOOK
# Builds it, boots straight into the field, where a message box is open, and
# with no button pressed expects the box to close by itself (which the
# unmodified game never does).
set -e
cd "$(dirname "$0")/.."
tools/docker.sh make -j16 mod MOD="$*"
python3 tools/debug_disc.py iso/field
make iso BUILDDIR=build/mod FILES=iso/field ISO_OUT=iso/mod.iso
tools/boot_test.sh --name mod --steps 'expect field-closed 30' iso/mod.iso
