/* Parked: score 1525. The order of the loads and stores of the light differs. */
#include "common.h"

typedef struct {
    f32 unk0[5];            /* +0x0 */
    f32 fog[3];             /* +0x14 */
    u8 pad20[0x10];
    f32 unk30[3];
} View001215C0;

typedef struct {
    s32 unk0;
    u8 pad4[0x28];
} Lamp001215C0;

typedef struct {
    f32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 colour[4];          /* +0x10 */
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 place[3];           /* +0x30 */
    f32 direction[3];       /* +0x3C */
    Lamp001215C0 lamp[16];  /* +0x48 */
} Light001215C0;

typedef struct {
    f32 unk0[15];
    f32 unk3C;
} Shadow001215C0;

typedef struct {
    s32 flags;
    f32 now;
    f32 step;
} Dim001215C0;

extern View001215C0 D_001655E8;
extern Light001215C0 D_00164B50;
extern f32 D_0016D750[];
extern f32 D_00164E58[];
extern Dim001215C0 D_0016D720;
extern s32 D_0016D74C;

/* Sets the lights of the battle back to the stage's own. */
void func_001215C0(void) {
    View001215C0 *view = &D_001655E8;
    Light001215C0 *light = &D_00164B50;
    s32 i;

    light->unk4 = 0;
    light->unk8 = view->unk0[4];
    light->colour[0] = view->unk0[0];
    light->colour[1] = view->unk0[1];
    light->colour[2] = view->unk0[2];
    light->colour[3] = view->unk0[3];
    light->unk20 = 0.5f;
    light->unk2C = 1.0f;
    light->place[0] = view->unk30[0];
    light->place[1] = view->unk30[1];
    light->place[2] = view->unk30[2];
    D_0016D750[0] = light->direction[0] = view->fog[0];
    D_0016D750[1] = light->direction[1] = view->fog[1];
    D_0016D750[2] = light->direction[2] = view->fog[2];
    light->unk0 = 1.0f;
    light->unkC = 1.0f;
    light->unk24 = 1.0f;
    light->unk28 = 1.0f;
    ((void (*)(f32 *)) *(s32 *)0x100AA4)(light->direction);
    for (i = 0; i < 16; i++) {
        light->lamp[i].unk0 = 0;
    }
    D_00164E58[15] = 1.0f;
    D_0016D720.step = 0.0f;
    D_0016D720.now = 1.0f;
    D_0016D74C = 0;
    D_00164E58[0] = 1.0f;
    D_00164E58[14] = 0.01f;
    D_00164E58[6] = -D_00164B50.direction[2] / D_00164B50.direction[1];
    D_00164E58[4] = -D_00164B50.direction[0] / D_00164B50.direction[1];
    D_00164E58[8] = 0.0f;
    D_00164E58[12] = 0.01f;
    D_00164E58[1] = 0.0f;
    D_00164E58[5] = 0.0f;
    D_00164E58[9] = 0.0f;
    D_00164E58[13] = 0.01f;
    D_00164E58[2] = 0.0f;
    D_00164E58[10] = 1.0f;
    D_00164E58[3] = 0.0f;
    D_00164E58[7] = 0.0f;
    D_00164E58[11] = 0.0f;
    ((void (*)(void)) *(s32 *)0x103308)();
    ((void (*)(s32)) *(s32 *)0x103358)(1);
    ((void (*)(f32)) *(s32 *)0x103360)(10000.0f);
}
