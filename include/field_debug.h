#ifndef FIELD_DEBUG_H
#define FIELD_DEBUG_H

#include "slots.h"
#include "field_pad.h"

/*
 * The field's debug menu (FIELD.BIN 0x178000-0x191000, docs/binaries.md).
 * Its pages draw with the main executable's text routines, reached through the
 * table at 0x100800; a position is (row << 16) | column. The table is one
 * of words: read as such, a pointer is loaded after the stores of words
 * before the call. The calls return nothing: with a result the compiler picks
 * other registers.
 */
#define DebugPrintf ((void (*)(s32, const char *, ...))*(s32 *)njPrintSlot)
#define DebugPuts ((void (*)(s32, const char *))*(s32 *)njPrintCSlot)
#define DebugColor ((void (*)(u32))*(s32 *)njPrintColorSlot)

/*
 * The page shown, category << 8 | item. 0 is the top menu, 0x100 and 0x200 the
 * two submenus, 0x300 and up the other tools; item 0 of a category is its list.
 */
extern s32 gDebugPage;

/* bit n of a flags word, computed in 64 bits as the debug pages do */
static __inline__ u64 DebugFlagBit(u64 v, s32 n) {
    return (v >> n) & 1;
}

#endif
