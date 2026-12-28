#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct CamState {
    f32 v[16];
} CamState;

typedef struct OccCam {
    s32 kind;
    u8 pad4[4];
    f32 values[8];
    f32 roll;
    s32 frames;
    u8 pad30[1];
} OccCam;

void func_002226B0(void *);
void func_00223A40(CamState *, f32 *);
void func_00223B30(CamState *, s32);
void func_00222998(void);
void func_00223CC0(void *, s32);
void func_00223798(void);

void func_001F1450(OccEntry *o) {
    OccCam *s = (OccCam *)((u8 *)(o) + 0x20);
    CamState cam;
    f32 extra[12];
    s32 i;
    s32 v;

    switch (((OccCam *)((u8 *)(o) + 0x20))->kind) {
    case 0:
        func_002226B0((u8 *)o + 0x24);
        if (s->frames > 0) {
            func_00223A40(&cam, extra);
            v = cam.v[13];
            cam.v[13] = 0;
            func_00223B30(&cam, 0x2000);
            for (i = 0; i < s->frames; i++) {
                func_00222998();
            }
            cam.v[13] = v;
            func_00223B30(&cam, 0x2000);
        }
        if (o->flags & 0x100) {
            func_00223CC0((u8 *)s + 0x30, 0xFFFF);
        }
        break;
    case 1:
        func_00223798();
        break;
    case 2:
        func_00223A40(&cam, extra);
        cam.v[1] = s->values[0];
        cam.v[2] = s->values[1];
        cam.v[3] = s->values[2];
        cam.v[4] = s->values[3];
        cam.v[5] = s->values[4];
        cam.v[6] = s->values[5];
        cam.v[7] = s->values[6];
        cam.v[8] = s->values[7];
        cam.v[13] = s->roll;
        func_00223B30(&cam, 0xFFFF);
        if (o->flags & 0x100) {
            func_00223CC0((u8 *)o + 0x50, 0xFFFF);
        }
        break;
    }
}
