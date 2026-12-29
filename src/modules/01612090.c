#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlMoviePlayerPtr[];

void FxMod161MovieFrame(s32 a0, s32 a1, s32 a2, s32 a3) {
    s32 v10;
    s32 v14;
    s32 v18;
    s32 pad1C;
    f32 v20[256];
    v10 = a0;
    v14 = M(s32, v10, 0x14);
    switch (M(s32, v14, 0x40)) {
    case 0:
    case 1:
        break;
    case 2:
        if (a1 >= 97) {
            M(s32, v14, 0x40)++;
            M(s32, v10, 0xc) = 0;
            M(s32, v10, 0x8)++;
        }
        break;
    case 3:
        if (a1 >= 98) {
            M(s32, v14, 0x40)++;
            EnvSkySetColor(1.0f, 1.0f, 1.0f);
            BtlUnitsSetSpeed(M(s32, v10, 0x18), 2, 1.0f);
            movSetBlendMode(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 4);
            v18 = 0;
            while (v18 < 8) {
                v20[v18] = 0;
                v18 = (v18 + 1);
            }
            v18 = 8;
            while (v18 < 16) {
                v20[v18] = (((f32)(v18 - 8)) / 8.0f);
                v18 = (v18 + 1);
            }
            v18 = 16;
            while (v18 < 0x100) {
                v20[v18] = 1.0f;
                v18 = (v18 + 1);
            }
            func_00256A78(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, ((u8 *)v20));
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 0, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 2, 0.0f, 1.0f, 1.0f, 1.0f);
            movSetVertexColor(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 3, 0.0f, 1.0f, 1.0f, 1.0f);
        }
        break;
    case 4:
        if (a1 >= 99) {
            M(s32, v14, 0x40)++;
            ((s32 (*)(s32, s32))(M(s32, *(s32 *)(*(s32 *)(*(s32 *)btlMoviePlayerPtr)), 0x28)))(*(s32 *)(*(s32 *)btlMoviePlayerPtr), 1);
        }
        break;
    case 5:
        if (a1 >= 180) {
            M(s32, v14, 0x40)++;
            M(s32, v10, 0xc) = 0;
            M(s32, v10, 0x8)++;
        }
        break;
    case 6:
        break;
    case 7:
        if (a1 >= 197) {
            M(s32, v14, 0x40)++;
            BtlUnitHitAreaTargets(M(s32, v10, 0x18), 0);
        }
        break;
    case 8:
        if (a1 >= 245) {
            M(s32, v14, 0x40)++;
            M(s32, v10, 0x8)++;
            M(s32, v10, 0xc) = 0;
            M(s32, v14, 0xd4)++;
            M(s32, v14, 0xd8) = 0;
        }
        break;
    }
    switch (a1) {
    case 17:
        SePlayEx(0x63c, 1, 0, 0);
        SePlayEx(0x63d, 1, 64, 0);
        SePlayEx(0x63e, 1, 192, 0);
        break;
    case 98:
        SePlayHeld(0x63f, 0);
        break;
    case 190:
        SePlayHeld(0x640, 0);
        break;
    case 220:
        SePlayHeld(0x641, 0);
        break;
    }
}
