#include "common.h"
#include "btl_unit.h"

typedef struct {
    s32 state;
    s32 flags;
    f32 time;
    void *data;
} Unk16E9D8;

typedef struct {
    s32 id;
} Unk12EB70;

extern Unk16E9D8 fxCastAuras[];
extern void FxCastRingUpdate(Unk12EB70 *);
extern void FxCastMotesUpdate(Unk12EB70 *);
extern void FxStatusIconsUpdate(Unk12EB70 *);
extern void FxFailLabelUpdate(Unk12EB70 *);
extern void FxStoredDamageMarkUpdate(Unk12EB70 *);

void FxUnitUpdate(Unk12EB70 *p) {
    if (fxCastAuras[p->id].state > 0) {
        switch (fxCastAuras[p->id].state) {
        case 1:
            FxCastRingUpdate(p);
            break;
        case 3:
            FxCastMotesUpdate(p);
            break;
        }
    }
    FxStatusIconsUpdate(p);
    FxFailLabelUpdate(p);
    FxStoredDamageMarkUpdate(p);
}
