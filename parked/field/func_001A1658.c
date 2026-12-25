#include "common.h"

/* PARKED at score 425: the two step increments are merged here and not on the disc. */

extern s8 D_002372B8; /* step */
extern s32 D_00246840[9];
extern u8 *D_0023A3AC;

void *func_00208B40(s32 size);
s32 func_00208260(s32 file, s32 part, void *(*alloc)(s32));
s32 func_002081E8(s32 request);
s32 func_00208238(s32 request);
void *func_00208210(s32 request);
void func_002081C8(s32 request);
void func_00208BF0(void *buffer);

#define memCopy (*(void (**)(void *, void *, s32))0x1007A8)

/* Loads the nine parts of file 0xA4; returns 1 when done. */
s32 func_001A1658(void) {
    s32 i;

    switch (D_002372B8) {
    case 0:
        D_002372B8++;
        break;
    case 1:
        for (i = 0; i < 9; i++) {
            D_00246840[i] = func_00208260(0xA4, i, func_00208B40);
        }
        D_002372B8++;
        break;
    default: {
        s32 request = D_00246840[D_002372B8 - 2];

        if (func_002081E8(request) == 2) {
            u8 *dest = D_0023A3AC + ((D_002372B8 - 2) << 11);
            s32 sectors = func_00208238(request);
            void *data = func_00208210(request);

            memCopy(dest, data, sectors << 11);
            func_00208BF0(data);
            func_002081C8(request);
            D_002372B8++;
        }
        break;
    }
    }
    if (D_002372B8 == 0xB) {
        D_002372B8 = 0;
        return 1;
    }
    return 0;
}
