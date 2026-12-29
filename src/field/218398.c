#include "common.h"

extern f32 gLightSpecOffset;
extern f32 gLightSpecOffsetY;
extern f32 gLightSpecOffsetZ;

void LightGetSpecOffset(f32 *arg0, f32 *arg1, f32 *arg2) {
    if (arg0 != 0) {
        *arg0 = gLightSpecOffset;
    }
    if (arg1 != 0) {
        *arg1 = gLightSpecOffsetY;
    }
    if (arg2 != 0) {
        *arg2 = gLightSpecOffsetZ;
    }
}

typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0x40];
    u8 *unk44;
} S2183D0;

typedef struct {
    s32 used;
    s32 unk4;
    u8 *key;
    u8 data[1];
} S2183D0Entry;

extern u8 *ChrModelFindPart(s32, s32);
extern S2183D0Entry *PartTexFind(u8 *);
extern S2183D0Entry *PartTexFindFree(void);

void FldPointLightAttachPart(S2183D0 *arg0, s32 arg1, s32 arg2) {
    u8 *key;
    S2183D0Entry *e;

    if (arg1 != 0) {
        arg0->unk3 |= 2;
        key = ChrModelFindPart(arg1, arg2);
        if (key != 0) {
            e = PartTexFind(key);
            if (e == 0) {
                e = PartTexFindFree();
                e->unk4 = arg1;
                e->key = key;
                e->used++;
            }
            arg0->unk44 = e->data;
        }
    }
}
