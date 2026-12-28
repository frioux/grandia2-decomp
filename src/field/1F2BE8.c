#include "common.h"
#include "field_occs.h"
#include "field_evtarea.h"

typedef struct ModelPos {
    u8 pad0[8];
    f32 pos[3];
} ModelPos;

typedef struct Chr {
    u8 pad0[0x14];
    s32 vel[3];
    s32 heading;
    ModelPos *model;
} Chr;

s32 OccIsActive(s32);
Chr *func_001CEE38(s32);
f32 func_001F35D8(f32 *, f32 *);
void OccWake(s16);
void func_00207828(s32, s32);
s32 EvtAreaGetResult(s16);

void OccsUpdate(void) {
    s32 i;
    s32 j;
    s32 idx;
    s32 a;
    s32 found;
    OccsEntry *it;
    Chr *e;
    EvtArea *o;

    for (i = 0; i < D_0023934C->count; i++) {
        it = &D_0023934C->items[i];
        if (it->flags & 0x10) {
            switch (it->state) {
            case 0:
                break;
            case 1:
                if (OccCondCheck(&it->cond) == 0) {
                    it->state = 0;
                    it->flags &= ~0x10;
                    break;
                }
                it->state = 2;
                it->flags &= ~0x20;
            case 2:
                for (idx = it->idx; idx < 32;) {
                    if (it->cmds[idx].op == 1) {
                        if (it->cmds[idx].arg < (s16)++it->timer) {
                            idx++;
                            it->timer = 0;
                        }
                        break;
                    } else if (it->cmds[idx].op == 2) {
                        if (OccIsActive(it->cmds[idx].arg) != 0) {
                            break;
                        }
                        idx++;
                    } else if (it->cmds[idx].op == 3) {
                        a = it->cmds[idx].arg;
                        if (it->cmds[a].op != 0x101) {
                            idx++;
                        } else {
                            if (OccIsActive(it->cmds[a].arg) != 0) {
                                break;
                            }
                            idx++;
                        }
                    } else if (it->cmds[idx].op == 4) {
                        e = func_001CEE38(0);
                        o = EvtAreaGet(it->areaId);
                        if (e != 0 && o != 0) {
                            e->heading = (double)func_001F35D8(o->pos, e->model->pos) * 65536.0 / 360.0;
                            e->vel[0] = 0;
                            e->vel[1] = 0;
                            e->vel[2] = 0;
                        }
                        idx++;
                    } else if (it->cmds[idx].op == 0x101) {
                        OccWake(it->cmds[idx++].arg);
                    } else if (it->cmds[idx].op == 0x102) {
                        OccsWake(it->cmds[idx++].arg);
                    } else if (it->cmds[idx].op == 0) {
                        idx++;
                    } else {
                        idx++;
                        func_00207828(0x50001, 0);
                    }
                }
                if (idx >= 32) {
                    if ((it->flags & 1) && !(it->flags & 0x20)) {
                        it->idx = 0;
                        it->timer = 0;
                    } else {
                        it->timer = 0;
                        it->state = 0;
                        it->idx = 0;
                        it->flags &= ~0x10;
                    }
                } else {
                    it->idx = idx;
                }
                break;
            default:
                func_00207828(0x50000, 0);
                break;
            }
        } else {
            if ((it->flags & 0x82) == 2 && OccCondCheck(&it->cond) == 1) {
                it->flags |= 0x80;
                OccsWake(i);
            }
            a = EvtAreaGetResult(it->areaId);
            found = 0;
            if (a & 1) {
                if (it->flags & 4) {
                    for (j = 0; j < D_0023934C->count; j++) {
                        OccsEntry *p = &D_0023934C->items[j];
                        if ((p->flags & 0x14) == 0x14 && i != j) {
                            found = 1;
                            break;
                        }
                    }
                }
                if (!found) {
                    OccsWake(i);
                } else {
                    EvtAreaGet(it->areaId)->result &= ~1;
                }
            }
        }
    }
}
