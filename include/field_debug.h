#ifndef FIELD_DEBUG_H
#define FIELD_DEBUG_H

/*
 * The field's debug menu (FIELD.BIN 0x178000-0x191000, docs/binaries.md).
 * Its pages draw with the main executable's text routines, reached through the
 * table at 0x100800; a position is (row << 16) | column. The pointers are
 * declared void: with a result the compiler picks other registers.
 */
#define DebugPrintf (*(void (**)(s32, const char *, ...))0x100810)
#define DebugPuts (*(void (**)(s32, const char *))0x100818)
#define DebugColor (*(void (**)(u32))0x10081C)

/* a controller as the main loop reads it */
typedef struct {
    u8 pad0[8];
    u32 held;
    u32 unkC;
    u32 pressed; /* went down this frame */
} DebugPad;

extern DebugPad *gFieldPad; /* port 1, read every frame by the main loop */

/*
 * The page shown, category << 8 | item. 0 is the top menu, 0x100 and 0x200 the
 * two submenus, 0x300 and up the other tools; item 0 of a category is its list.
 */
extern s32 gDebugPage;

#endif
