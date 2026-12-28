#include "common.h"

typedef struct  {
    s32 index;
    u8 unk4[0x54];
    s32 target;
    u8 unk5C[0x24];
    f32 position[3];
    u8 unk8C[0x1C8];
} Actor;
typedef struct  {
    s32 state;
    s32 timer;
    u8 unk8[0x10];
    Actor *actor;
    u8 unk1C[0x14];
    f32 x;
    f32 y;
    u8 unk38[4];
    s32 phase;
    u8 unk40[0x34];
    s32 count;
    s32 closing;
    f32 *focus;
    u8 unk80[0x10];
    f32 points[5][2];
    s32 unkB8;
    u8 unkBC[0xC];
    s32 cursor[4];
} Command;
extern Command *D_001703A0;
extern Actor D_00161B18[];
extern void SePlay(s32, s32);
extern void func_00141518(Actor *, s32);
extern void PanelSetValue(s32, s32, s32);
extern void func_0013E100(s32, Actor *);
extern void func_00141680(void);
extern void func_00143348(void);
extern void func_0010C988(f32 *, s32);
extern void func_00133390(void);
extern void func_0011A400(s32);
extern void CameraStart(s32, s32, Actor *, s32);
extern void BattleFree(void *);

void func_00139E18(u32 state) {
    s32 i;
    s32 j;
    switch (state) {
        case 0x10:
            SePlay(0x10, 0);
            D_001703A0->x = 420.0f;
            D_001703A0->y = -60.0f;
            func_00141518(D_001703A0->actor, D_001703A0->cursor[D_001703A0->actor->index]);
            PanelSetValue(4, 0x10, 1);
            D_001703A0->phase = 2;
            break;
        case 0x22:
        case 0x23: {
            s32 mode = state != 0x23;
            if (D_001703A0->state == 0x10) {
                mode |= 0x10;
            }
            func_0013E100(mode, D_001703A0->actor);
            PanelSetValue(4, 0x12, 1);
            func_00141518(D_001703A0->actor, D_001703A0->cursor[D_001703A0->actor->index]);
            break;
        }
        case 0x26:
            func_00141680();
            func_00143348();
            break;
        case 0x40:
        case 0x41:
        case 0x42:
        case 0x43: {
            Actor *target = &D_00161B18[D_001703A0->actor->target];
            if (D_001703A0->count < 13) {
                func_00141518(target, D_001703A0->cursor[target->index]);
                D_001703A0->phase = 3;
            } else {
                func_00141680();
                D_001703A0->phase = 8;
            }
            PanelSetValue(4, 0x10, 1);
            D_001703A0->focus = target->position;
            D_001703A0->timer = 0;
            break;
        }
        case 0x45:
            func_0010C988(D_001703A0->points[0], 0);
            D_001703A0->unkB8 = 2;
            D_001703A0->phase = 0;
            for (i = 0; i < 4; i++) {
            for (j = i + 1; j < 5; j++) {
                if (D_001703A0->points[i][0] > D_001703A0->points[j][0]) {
                    f32 a = D_001703A0->points[i][0];
                    f32 b;
                    D_001703A0->points[i][0] = D_001703A0->points[j][0];
                    D_001703A0->points[j][0] = a;
                    b = D_001703A0->points[i][1];
                    D_001703A0->points[i][1] = D_001703A0->points[j][1];
                    D_001703A0->points[j][1] = b;
                }
            }
        }
            break;
        case 0:
            func_00141680();
            func_00133390();
            PanelSetValue(4, 0x10, 1);
            func_0011A400(D_001703A0->actor->index);
            CameraStart(1, 0x40, D_001703A0->actor, 0);
            BattleFree(D_001703A0);
            D_001703A0 = 0;
            return;
    }
    D_001703A0->state = state;
    D_001703A0->timer = 0;
    if (D_001703A0->closing != 0) {
        D_001703A0->closing = 4;
    }
}
