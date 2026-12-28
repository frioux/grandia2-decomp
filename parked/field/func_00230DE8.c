/* score 490 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    s32 unk0;
    s32 flags;
    f32 x;
    f32 y;
    f32 z;
} S249914;
typedef struct  {
    u8 pad0[0x24];
    f32 *position;
} S2498A4;
typedef struct  {
    s32 unk0;
    f32 x;
    f32 y;
} S249920;
extern S2498A4 *D_002498A4;
extern s16 D_00249910;
extern s16 D_00249918;
extern s16 D_0024991A;
extern S249914 *D_00249914;
extern f32 D_00249920[3];
extern s16 D_002498B0;
extern s16 D_0023B8DA;
extern s16 D_0023B9A0[];
extern f32 func_00231540(f32);
extern f32 func_002314E8(f32);
extern s32 SndAlloc(s32);
extern void SndPlay(s32, s32);

void func_00230DE8(void) {
    S249914 *obj;
    f32 *p;
    f32 range;
    float new_var;
    f32 dx;
    f32 dy;
    f32 dz;
    if (D_0023B8DA == 0) {
        return;
    }
    switch (D_00249918) {
        case 0: {
            if (D_0024991A > 0) {
                D_0024991A--;
                break;
            }
        }
            range = func_00231540(3.0f);
            obj = D_00249914;
            obj->y = 300.0f;
            obj->x = 4360.0f;
            new_var = 1.0f;
            if (range < new_var) {
            obj->z = 1000.0f;
        } else
            if (range < 2.0f) {
            obj->z = 650.0f;
        } else {
            obj->z = 300.0f;
        }
            D_00249920[0] = 0.0f;
            D_00249914->flags &= ~8;
            D_00249918 = 1;
            D_00249920[1] = -28.0f;
            do {
        }
        while (0);
            do {
            D_00249920[2] = 0.0f;
        }
        while (0);
            break;
        case 1:
            D_00249920[1] += -4.0f;
            obj = D_00249914;
            p = D_002498A4->position;
            obj->x += D_00249920[0];
            obj->y += D_00249920[1];
            obj->z += D_00249920[2];
            dz = obj->z - p[4];
            dx = obj->x - p[2];
            dy = obj->y - p[3];
            if (((*((f32 (**)(f32)) 0x100A4C))((dx * dx) + (dz * dz)) < 20.0f) && (__builtin_fabsf(dy) < 40.0f)) {
            D_00249918 = 2;
            D_002498B0 = 150;
            do {
            }
            while (0);
            SndPlay(SndAlloc(0xDB7), 0xDB7);
        }
            if (D_00249914->y < (-100.0f)) {
            D_00249918 = 3;
        }
            break;
        case 2:
            if (D_002498B0 > 0) {
            D_002498B0--;
            p = D_002498A4->position;
            D_00249914->x = p[2];
            D_00249914->y = p[3];
            D_00249914->z = p[4];
            break;
        }
            D_00249920[0] = func_00231540(15.0f);
            D_00249920[1] = 0.0f;
            D_00249920[2] = func_002314E8(15.0f);
            D_00249918 = 3;
            break;
        case 3:
            D_00249920[1] += -4.0f;
            ;
            D_00249914->x += D_00249920[0];
            D_00249914->y += D_00249920[1];
            D_00249914->z += D_00249920[2];
            if (D_00249914->y < (-500.0f)) {
            D_00249914->flags |= 8;
            D_00249918 = 0;
            D_0024991A = D_0023B9A0[D_0023B8DA] + func_00231540(30.0f);
        }
            break;
    }
}
