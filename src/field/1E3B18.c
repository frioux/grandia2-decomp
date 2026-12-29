#include "common.h"
#include "field_occ.h"

struct OccCond;
struct OccEntry;
s32 EvtAreaGetResult(s32);
s32 EvtFlagGetByType(s32, s32);
void OccCallBackward(struct OccEntry *);
void OccCallBackwardStart(struct OccEntry *);
void OccCallBegin(struct OccEntry *);
void OccCallForward(struct OccEntry *);
void OccCallForwardStart(struct OccEntry *);
s32 OccCondCheck(struct OccCond *);
void OccEnd(struct OccEntry *);
void OccUpdate(void);
void OccWake(s16);

#include "field_occ.h"

extern s16 gOccKindPassTable[];
void OccUpdate(void) {
    s32 pass;
    s32 i;
    OccEntry *e;
    s32 r;
    s32 r2;

    if (EvtFlagGetByType(1, 0xC4)) {
        return;
    }
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < occTable->count; i++) {
            e = &occTable->items[i];
            if (gOccKindPassTable[e->kind] != pass) {
                continue;
            }
            if (e->flags & 0x10) {
                switch (e->state) {
                case 0:
                    break;
                case 1:
                    if (OccCondCheck(&e->cond) == 0) {
                        e->state = 0;
                        e->flags &= ~(0x10 | 0x20);
                        break;
                    }
                    e->state = 2;
                    e->flags &= ~0x20;
                    e->timer = e->unk1A;
                case 2:
                    if (e->timer > 0) {
                        e->timer--;
                        break;
                    }
                    e->state = 3;
                    e->timer = e->unk1C;
                    OccCallBegin(e);
                    if (!(e->flags & 0x10)) {
                        break;
                    }
                case 3:

                state3:
                    if (e->timer > 0) {
                        e->timer--;
                        break;
                    }
                    e->state = 4;
                    OccCallForwardStart(e);
                    if (e->flags & 0x10) {
                        if (e->timer > 0) {
                            e->timer--;
                            OccCallForward(e);
                        } else {
                            OccEnd(e);
                        }
                    }
                    break;
                case 4:
                    if (e->timer > 0) {
                        e->timer--;
                        OccCallForward(e);
                        break;
                    }
                    if (e->flags & 0x40) {
                        r2 = EvtAreaGetResult(e->unk6);
                        if (((r2 & 0xF) >> 1) == 3 && (r2 & 1)) {
                            break;
                        }
                        e->state = 5;
                        e->timer = e->unk1E;
                        goto state5;
                    }
                    if ((e->flags & 0x1) && !(e->flags & 0x20)) {
                        e->state = 3;
                        e->timer = e->unk1C;
                        goto state3;
                    }
                    OccEnd(e);
                    break;
                case 5:
                state5:
                    if (e->timer > 0) {
                        e->timer--;
                        break;
                    }
                    e->state = 6;
                    OccCallBackwardStart(e);
                case 6:
                    if (e->timer > 0) {
                        e->timer--;
                        OccCallBackward(e);
                        break;
                    }
                    if ((e->flags & 0x1) && !(e->flags & 0x20)) {
                        e->state = 3;
                        e->timer = e->unk1C;
                        goto state3;
                    }
                    OccEnd(e);
                    break;
                default:
                    e->state = 0;
                    e->flags &= ~(0x10 | 0x20);
                    break;
                }
            } else {

                if ((*(u32 *)((u8 *)e + 0x14) & 0x820000) == 0x20000
                    && OccCondCheck(&e->cond) == 1) {
                    e->flags |= 0x80;
                    OccWake(i);
                }
                r = EvtAreaGetResult(e->unk6);
                if (e->kind == 12) {
                    if (r & 0xF0) {
                        *(u16 *)&e->params.raw[0xC] = r >> 4;
                        OccWake(i);
                    }
                } else {
                    switch ((r & 0xE) >> 1) {
                    case 0:
                    case 1:
                    case 3:
                    case 4:
                        if (r & 1) {
                            OccWake(i);
                        }
                        break;
                    case 2:
                        if (r & 1) {
                            OccWake(i);
                        }
                        break;
                    }
                }
            }
        }
    }
}
