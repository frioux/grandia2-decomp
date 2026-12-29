#include "common.h"

typedef struct {
    s32 state;
    s32 timer;
    void *data;
} Unk1702E0;

extern void *BattleAlloc(s32 size);
extern Unk1702E0 *btlHudStatChanges[];

void BtlHudStatChangeShow(s32 *index, void *data) {
    Unk1702E0 *p = btlHudStatChanges[*index];

    if (data != 0) {
        if (p == 0) {
            p = btlHudStatChanges[*index] = BattleAlloc(sizeof(Unk1702E0));
        }
        p->data = data;
        p->timer = 0;
        p->state = 0;
    }
}
