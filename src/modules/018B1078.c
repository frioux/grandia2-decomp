#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlEnemiesLeftPtr[];
extern u8 btlActingUnitPtr[];
extern u8 btlRewardPtr[];
extern s32 func_018B0FE0(s32);
extern s32 BtlMod18BStateDieFree(s32);
extern s32 func_018B1A20(s32);
extern s32 BtlMod18BDrawExtra();

void func_018B1078(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x120);
    v8 = M(s32, a0, 0x118);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x4c) = 0;
            if (M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x134) <= 0) {
                M(s32, a0, 0x50) = 2;
                return;
            }
            M(s32, a0, 0x118) = BattleAlloc(0x288);
            v8 = M(s32, a0, 0x118);
            SePlay(21, (a0 + 128));
            BtlSchedActStart(a0);
            CameraStart(2, 64, a0, 0);
            M(s32, a0, 0x54)++;
        case 1:
            func_018B0FE0(a0);
            if (!((M(s32, a0, 0x4c) < 33) || M(s32, v8, 0x284))) {
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
            }
            break;
        }
        break;
    case 1:
        switch (M(s32, a0, 0x54)) {
        case 0:
            BtlEnemyDrop(((M(s32, a0, 0x250)) & 0xffff), (a0 + 128));
            if ((((M(s32, a0, 0x250)) & 0xffff) < 3)) {
                M(s32, *(s32 *)btlRewardPtr, 0x4) = ((M(s32, *(s32 *)btlRewardPtr, 0x4)) + (M(s32, v4, 0xb8)));
            }
            M(s32, a0, 0x250) = 0;
            *(s32 *)(*(s32 *)btlRewardPtr) = ((*(s32 *)(*(s32 *)btlRewardPtr)) + (M(s32, v4, 0xac)));
            M(s32, *(s32 *)btlRewardPtr, 0x8) = ((M(s32, *(s32 *)btlRewardPtr, 0x8)) + (M(s32, v4, 0xb0)));
            M(s32, *(s32 *)btlRewardPtr, 0xc) = ((M(s32, *(s32 *)btlRewardPtr, 0xc)) + (M(s32, v4, 0xb4)));
            func_018B1A20(a0);
            M(f32, v8, 0x280) = 1.0f;
            M(s32, a0, 0x100) = BtlMod18BDrawExtra;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (!((M(s32, a0, 0x4c) < 17) || !(0.0f < M(f32, v8, 0x280)))) {
                M(f32, v8, 0x280) = (M(f32, v8, 0x280) - 0.015625f);
                if (M(f32, v8, 0x280) <= 0.0f) {
                    M(s32, a0, 0x100) = 0;
                    M(s32, a0, 0x4c) = 0;
                    M(s32, a0, 0x54)++;
                }
            }
            if (M(s32, a0, 0x4c) == 32) {
                BtlSchedActFinish(*(s32 *)a0);
            }
            vC = 0;
            while (vC < 8) {
                ((struct { u8 pad[0x1a0]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x1a0]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a + ((struct { u8 pad[0x200]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a);
                ((struct { u8 pad[0x1a4]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x1a4]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a + ((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a);
                ((struct { u8 pad[0x1a8]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x1a8]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a + ((struct { u8 pad[0x208]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a);
                ((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a - 0.5f);
                if (!(!(((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a < 0.0f) || !(((struct { u8 pad[0x1a4]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a <= 1e+01f))) {
                    ((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a * -0.5f);
                    ((struct { u8 pad[0x200]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x200]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a * 0.7f);
                    ((struct { u8 pad[0x208]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = (((struct { u8 pad[0x208]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a * 0.7f);
                    if (((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a < 2.0f) {
                        ((struct { u8 pad[0x200]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = ((struct { u8 pad[0x204]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = ((struct { u8 pad[0x208]; struct { f32 a; u8 p[8]; } e[1]; } *)v8)->e[vC].a = 0.0f;
                    }
                } else {
                    ((struct { u8 pad[20]; struct { s32 a; u8 p[48]; } e[1]; } *)v8)->e[vC].a = ((((struct { u8 pad[20]; struct { s32 a; u8 p[48]; } e[1]; } *)v8)->e[vC].a) + (((struct { u8 pad[0x260]; struct { s32 a; } e[1]; } *)v8)->e[vC].a));
                }
                vC = (vC + 1);
            }
            break;
        case 2:
            if (M(s32, a0, 0x4c) >= 4) {
                if (!((*(s32 *)(*(s32 *)btlEnemiesLeftPtr) <= 0) || (*(s32 *)(*(s32 *)btlActingUnitPtr) != 12))) {
                    CameraStart(1, 128, 0, 0);
                }
                BtlUnitSetState(a0, 1);
                BtlMod18BStateDieFree(a0);
                return;
            }
            break;
        }
        break;
    case 2:
        if (M(s32, a0, 0x4c) >= 32) {
            BtlEnemyDrop(((M(s32, a0, 0x250)) & 0xffff), (a0 + 128));
            if ((((M(s32, a0, 0x250)) & 0xffff) < 3)) {
                M(s32, *(s32 *)btlRewardPtr, 0x4) = ((M(s32, *(s32 *)btlRewardPtr, 0x4)) + (M(s32, v4, 0xb8)));
            }
            M(s32, a0, 0x250) = 0;
            *(s32 *)(*(s32 *)btlRewardPtr) = ((*(s32 *)(*(s32 *)btlRewardPtr)) + (M(s32, v4, 0xac)));
            M(s32, *(s32 *)btlRewardPtr, 0x8) = ((M(s32, *(s32 *)btlRewardPtr, 0x8)) + (M(s32, v4, 0xb0)));
            M(s32, *(s32 *)btlRewardPtr, 0xc) = ((M(s32, *(s32 *)btlRewardPtr, 0xc)) + (M(s32, v4, 0xb4)));
            BtlUnitSetState(a0, 1);
        }
        break;
    }
}
