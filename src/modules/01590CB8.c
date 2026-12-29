#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlMoviePlayerPtr[];

void FxMod159MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    v10 = a0;
    v14 = M(s32, v10, 0x14);
    switch (M(s32, v14, 0xc)) {
    case 0:
    case 1:
        break;
    case 2:
        if (a1 >= 138) {
            M(s32, v14, 0xc)++;
            M(s32, v10, 0xc) = 0;
            M(s32, v10, 0x8)++;
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
        }
        break;
    case 3:
        if (a1 >= 163) {
            M(s32, v14, 0xc)++;
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0);
        }
        break;
    }
    switch (a1) {
    case 63:
        SePlayEx(0x601, 1, 0, 0);
        break;
    case 85:
        SePlayEx(0x600, 1, 0, 0);
        break;
    case 91:
        SePlayEx(0x602, 1, 0, 0);
        break;
    case 138:
        SePlayEx(0x603, 1, 0, 0);
        break;
    case 163:
        SePlayEx(0x604, 1, 32, 0);
        SePlayEx(0x605, 1, 223, 0);
        break;
    case 240:
        SePlayEx(0x606, 1, 0, 0);
        break;
    }
}
