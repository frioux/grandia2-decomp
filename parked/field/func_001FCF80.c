/* the bump allocator: one register differs, the disc reloads the top pointer after the alignment branch. */
#include "common.h"

extern u32 D_00247270;
extern u32 D_00247274;
#define END D_00247270
#define TOP D_00247274
extern void func_00207768(void);

u32 func_001FCF80(u32 size) {
    u32 block = TOP;
    u32 next;

    if (block & 0x1F) {
        block = (block & ~0x1F) + 0x20;
    }
    next = TOP + size;
    if (next & 0x1F) {
        next = (next & ~0x1F) + 0x20;
    }
    if (next >= END) {
        func_00207768();
        return 0;
    }
    TOP = next;
    return block;
}
