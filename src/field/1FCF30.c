#include "common.h"

extern void FieldHeapFree();
extern s32 gFieldTenantKeptFile;
extern s32 gFieldObjKeptFile;
extern s32 gFieldArenaBase;
extern u32 gFieldArenaEnd;
extern u32 gFieldArenaTop;
extern void FieldErrorSet(void);

void FieldArenaReset(void) {
    gFieldArenaTop = gFieldArenaBase;
    if (gFieldObjKeptFile != 0) {
        FieldHeapFree(gFieldObjKeptFile);
    }
    if (gFieldTenantKeptFile != 0) {
        FieldHeapFree(gFieldTenantKeptFile);
    }
}

static inline u32 Align32(u32 x) {
    return (x & 0x1F) ? (x & ~0x1F) + 0x20 : x;
}

/* The field's arena: gFieldArenaTop is its top, gFieldArenaEnd its end. Returns a
 * 32-byte aligned block, or 0 when it is full. */
u32 FieldArenaAlloc(u32 size) {
    u32 block = Align32(gFieldArenaTop);
    u32 next = Align32(gFieldArenaTop + size);

    if (next >= gFieldArenaEnd) {
        FieldErrorSet();
        return 0;
    }
    gFieldArenaTop = next;
    return block;
}
