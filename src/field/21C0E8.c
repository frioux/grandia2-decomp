#include "common.h"

typedef struct {
    u8 pad0[0xC];
    void *model;
} ChrPart;

typedef struct {
    u8 pad0[0x10];
    ChrPart parts[4];
    u8 pad50[4];
    s32 split;
} ChrPartData;

typedef struct {
    u8 pad0[8];
    s16 flags;
    u8 padA[2];
    void *model;
    u8 pad10[0x3C];
    ChrPartData *data;
    u8 pad50[0x60];
    f32 time;
} ChrActor;

extern u8 gFieldShadowFlags;
extern u8 gDebugDispFlags;
extern s32 ChrTenantGetCount(void);
extern ChrActor *ChrTenantGet(s32);
extern void ShadowDrawModel(void *, f32);

void ShadowDrawTenants(void) {
    s16 mask;
    s32 count;
    s32 i;
    s32 j;
    ChrActor *actor;
    s16 flags;

    if (gDebugDispFlags & 2) {
        mask = (s8) gFieldShadowFlags >> 1;
        if (mask != 0) {
            count = ChrTenantGetCount();
            for (i = 0; i < count; i++) {
                actor = ChrTenantGet(i);
                flags = actor->flags;
                if ((flags & 0x1000) && (flags & 1) && (flags & 8)) {
                    if (actor->flags & 0x10) {
                        if (!(mask & 2)) {
                            continue;
                        }
                    } else {
                        if (!(mask & 1)) {
                            continue;
                        }
                    }
                    ShadowDrawModel(actor->model, actor->time);
                    if (actor->data != NULL && actor->data->split != 0) {
                        for (j = 1; j < 4; j++) {
                            void *model = actor->data->parts[j].model;

                            if (model != NULL) {
                                ShadowDrawModel(model, actor->time);
                            }
                        }
                    }
                }
            }
        }
    }
}
