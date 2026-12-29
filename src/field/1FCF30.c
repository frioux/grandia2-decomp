#include "common.h"

extern void FieldHeapFree();
extern s32 D_00239500;
extern s32 D_00239508;
extern s32 D_00247278;
extern u32 D_00247270;
extern u32 D_00247274;
extern void FieldErrorSet(void);

void FieldArenaReset(void) {
    s32 temp_a1;
    temp_a1 = D_00247278;
    D_00247274 = temp_a1;
    if (D_00239508 != 0) {
        FieldHeapFree(D_00239508, temp_a1);
    }
    if (D_00239500 != 0) {
        FieldHeapFree(D_00239500);
    }
}

static inline u32 Align32(u32 x) {
    return (x & 0x1F) ? (x & ~0x1F) + 0x20 : x;
}

/* The field's arena: D_00247274 is its top, D_00247270 its end. Returns a
 * 32-byte aligned block, or 0 when it is full. */
u32 FieldArenaAlloc(u32 size) {
    u32 block = Align32(D_00247274);
    u32 next = Align32(D_00247274 + size);

    if (next >= D_00247270) {
        FieldErrorSet();
        return 0;
    }
    D_00247274 = next;
    return block;
}
