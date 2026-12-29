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

void FldRainStart(void *);
void FldRainGetSetup(CamState *, f32 *);
void FldRainSetSetup(CamState *, s32);
void func_00222998(void);
void FldRainSetFlags(void *, s32);
void FldRainFree(void);

void func_001F1450(OccEntry *o) {
    OccCam *s = (OccCam *)((u8 *)(o) + 0x20);
    CamState cam;
    f32 extra[12];
    s32 i;
    s32 v;

    switch (((OccCam *)((u8 *)(o) + 0x20))->kind) {
    case 0:
        FldRainStart((u8 *)o + 0x24);
        if (s->frames > 0) {
            FldRainGetSetup(&cam, extra);
            v = cam.v[13];
            cam.v[13] = 0;
            FldRainSetSetup(&cam, 0x2000);
            for (i = 0; i < s->frames; i++) {
                func_00222998();
            }
            cam.v[13] = v;
            FldRainSetSetup(&cam, 0x2000);
        }
        if (o->flags & 0x100) {
            FldRainSetFlags((u8 *)s + 0x30, 0xFFFF);
        }
        break;
    case 1:
        FldRainFree();
        break;
    case 2:
        FldRainGetSetup(&cam, extra);
        cam.v[1] = s->values[0];
        cam.v[2] = s->values[1];
        cam.v[3] = s->values[2];
        cam.v[4] = s->values[3];
        cam.v[5] = s->values[4];
        cam.v[6] = s->values[5];
        cam.v[7] = s->values[6];
        cam.v[8] = s->values[7];
        cam.v[13] = s->roll;
        FldRainSetSetup(&cam, 0xFFFF);
        if (o->flags & 0x100) {
            FldRainSetFlags((u8 *)o + 0x50, 0xFFFF);
        }
        break;
    }
}
