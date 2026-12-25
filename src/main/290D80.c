#include "common.h"
/* G: 8 */

typedef struct  {
    s32 unk0[3];
    s32 flags;
    s32 first;
    s32 unk14;
    s32 count;
} W;
extern u16 D_003F9F28[];
extern W *D_0040191C;
extern s32 D_00401A60;
extern s32 D_00401A64;
extern void func_00290D68(W *);

void func_00290D80(s32 index, s32 arg, W *w) {
    if ((D_003F9F28[0] & 1) && (D_0040191C == 0)) {
        if ((w->flags & 0x10) && (index == ((w->first + w->count) - 1))) {
            if (w->flags & 8) {
                w->flags &= ~8;
            } else {
                w->flags |= 8;
            }
        } else {
            D_00401A60 = index;
            D_00401A64 = arg;
            D_0040191C = w;
            func_00290D68(w);
        }
    }
}
