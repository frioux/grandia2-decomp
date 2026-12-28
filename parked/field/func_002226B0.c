/* score 1375 - order of the final state copy */
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[4];
    f32 top;
    f32 bottom;
    f32 unkC;
    f32 density;
    f32 x;
    f32 spacing;
    f32 z;
    f32 speed;
    f32 frames;
} S2226B0;
typedef struct  {
    u8 pad0[0x44];
    f32 position[3];
} S2226B0Camera;
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
} S249768;
extern s32 camField[];
extern S249768 D_00249768;
extern void *D_0023B184;
extern void *D_0023B188;
extern void *D_0023B18C;
extern s32 D_0023B1A0;
extern f32 D_0023B1A4;
extern f32 D_0023B1A8;
extern f32 D_0023B1AC;
extern f32 D_0023B1B0;
extern f32 D_0023B1B8[3];
extern f32 D_0023B1C4;
extern s32 D_0023B1C8;
extern f32 D_0023B1CC;
extern s32 D_0023B1F0;
extern void *FieldHeapAlloc(s32);
extern void FieldHeapFree();
extern void func_002238F8(s32);
extern void func_00223A28(s32);
extern S2226B0Camera *func_00212DB8(void);

void func_002226B0(S2226B0 *obj) {
    s32 count;
    s32 drops;
    f32 value;
    f32 size;
    s32 i;
    S2226B0Camera *camera;
    if (D_0023B1A0 > 0) {
        return;
    }
    value = (obj->bottom - obj->top) / obj->spacing;
    value = __builtin_fabsf(value);
    value = (*((f32 (**)(f32)) ceilf_3Slot))(value);
    count = (s32) (*((f32 (**)(f32)) ceilf_3Slot))(value * obj->density);
    size = (obj->density * 0.2f) + 0.1f;
    D_0023B1CC = size;
    drops = (s32) (size * 32.0f);
    D_0023B184 = FieldHeapAlloc(count * 0x18);
    D_0023B188 = FieldHeapAlloc(count * 8);
    D_0023B18C = FieldHeapAlloc(drops << 4);
    if (((D_0023B184 == 0) || (D_0023B188 == 0)) || (D_0023B18C == 0)) {
        if (D_0023B18C != 0) {
            FieldHeapFree(D_0023B18C);
            D_0023B18C = 0;
        }
        if (D_0023B188 != 0) {
            FieldHeapFree(D_0023B188);
            D_0023B188 = 0;
        }
        if (D_0023B184 != 0) {
            FieldHeapFree();
            D_0023B184 = 0;
        }
        return;
    }
    for (i = 0; i < count; i++) {
        func_002238F8(i);
    }
    for (i = 0; i < drops; i++) {
        func_00223A28(i);
    }
    D_0023B1A0 = count;
    D_0023B1B8[0] = obj->x;
    D_0023B1A4 = obj->top;
    D_0023B1B8[1] = obj->spacing;
    do {
        D_0023B1A8 = obj->bottom;
    }
    while (0);
    D_0023B1AC = obj->unkC;
    D_0023B1B8[2] = obj->z;
    D_0023B1C8 = drops;
    do {
        D_0023B1B0 = obj->density;
    }
    while (0);
    D_0023B1F0 = (s32) obj->frames;
    D_0023B1C4 = obj->speed;
    camera = func_00212DB8();
    D_00249768.x = camera->position[0];
    D_00249768.y = camera->position[1];
    D_00249768.z = camera->position[2];
    D_00249768.angle = (((double) camField[0x16]) * 360.0) / 65536.0;
}
