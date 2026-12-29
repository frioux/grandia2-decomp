#include "common.h"

typedef struct {
    void *unk0;
} Unk165DA0;

typedef struct {
    u8 pad0[8];
    s32 flags;
} Unk12ED98;

extern Unk165DA0 *fxAfterimage;
extern void BattleFree();

void FxAfterimageStop(Unk12ED98 *p) {
    Unk165DA0 *obj = fxAfterimage;

    if (obj != NULL) {
        p->flags &= ~2;
        BattleFree(obj->unk0);
        BattleFree(obj);
        fxAfterimage = NULL;
    }
}
