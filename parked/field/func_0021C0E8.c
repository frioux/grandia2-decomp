/* score 1408 - 7 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

typedef struct {
    u8 pad0[0x10];
    void *tex;
} S21C0E8Part;

typedef struct {
    u8 pad0[0xC];
    S21C0E8Part unused;
} S21C0E8Pad;

typedef struct {
    u8 pad0[0x1C];
    void *unk1C;
    u8 pad20[0x34];
    s32 split;
} S21C0E8Data;

typedef struct {
    u8 pad0[8];
    s16 flags;
    u8 pad0A[2];
    void *model;
    u8 pad10[0x3C];
    S21C0E8Data *data;
    u8 pad50[0x60];
    f32 time;
} S21C0E8Actor;

extern u8 D_0023980B;
extern u8 gDebugDispFlags;
extern s32 ChrTenantGetCount(void);
extern S21C0E8Actor *ChrTenantGet(s32);
extern void ShadowDrawModel(void *, f32);

void func_0021C0E8(void) {
    s32 mask;
    s32 count;
    s32 i;
    s32 j;
    S21C0E8Actor *actor;

    if (gDebugDispFlags & 2) {
        mask = (s8)D_0023980B >> 1;
        if (mask != 0) {
            count = ChrTenantGetCount();
            for (i = 0; i < count; i++) {
                actor = ChrTenantGet(i);
                if ((actor->flags & 0x1000) && (actor->flags & 1) && (actor->flags & 8)) {
                    if (*(u16 *)&actor->flags & 0x10) {
                        if (!(mask & 2)) {
                            continue;
                        }
                    } else {
                        if (!(mask & 1)) {
                            continue;
                        }
                    }
                    ShadowDrawModel(actor->model, actor->time);
                    if (actor->data != 0 && actor->data->split != 0) {
                        for (j = 1; j < 4; j++) {
                            void *p = *(void **)((u8 *)actor->data + j * 16 + 0x1C);

                            if (p != 0) {
                                ShadowDrawModel(p, actor->time);
                            }
                        }
                    }
                }
            }
        }
    }
}
