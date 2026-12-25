#!/bin/sh
# Boot-test moved code, on the build machine after `make check`, with the
# arguments of tools/shift_test.py:
#   tools/shift_boot.sh --code-from 0 title copylogo       (works)
#   tools/shift_boot.sh --code-from 0x197000 field         (works)
#   tools/shift_boot.sh title                              (fails: data moves too)
# Relinks the named overlays (in the container), builds a disc and runs it: to
# the title screen, through its menu to the load screen, or, when field is one of them, straight into
# the field and out of its message box.
set -e
cd "$(dirname "$0")/.."
tools/docker.sh python3 tools/shift_test.py "$@"
case " $* " in
*" field "*)
    python3 tools/debug_disc.py iso/field
    make iso BUILDDIR=build/shift FILES=iso/field ISO_OUT=iso/shift.iso
    tools/boot_test.sh --name shift --steps 'expect field 60; press cross; expect field-closed 30' iso/shift.iso
    ;;
*)
    make iso BUILDDIR=build/shift ISO_OUT=iso/shift.iso
    tools/boot_test.sh --name shift --steps 'title; press start; wait 2; press cross; wait 4; differs title' iso/shift.iso
    ;;
esac
