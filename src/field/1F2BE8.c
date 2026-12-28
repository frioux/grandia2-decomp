#include "common.h"

typedef struct OccCondTerm {
    s16 type;
    s16 id;
    s16 value;
} OccCondTerm;

typedef struct OccCond {
    u16 op;
    OccCondTerm terms[2];
} OccCond;

typedef struct OccsCmd {
    s16 op;
    s16 arg;
} OccsCmd;

typedef struct OccsEntry {
    s8 state;
    s8 idx;
    s16 id;
    u16 timer;
    u16 flags;
    s16 areaId;
    OccCond cond;
    OccsCmd cmds[32];
} OccsEntry;

typedef struct OccsTable {
    s32 count;
    OccsEntry *items;
} OccsTable;

typedef struct EvtArea {
    s16 unk0;
    s16 id;
    s8 state;
    s8 target;
    s8 shape;
    u8 flags;
    s8 mode;
    u8 chk;
    s8 unkA;
    s8 result;
    void *link;
    u16 start;
    s16 count;
    f32 pos[3];
    f32 move[3];
    f32 ofs[3];
    f32 scale[3];
    s32 rot[3];
    f32 radius;
    union {
        f32 box[7];
        struct {
            f32 a[3];
            f32 b[3];
        } capsule;
        struct {
            f32 ofs[3];
            f32 radius;
            f32 height;
        } cylinder;
    } shapeData;
} EvtArea;

typedef struct EvtAreaTable {
    s32 count;
    EvtArea *areas;
} EvtAreaTable;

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

extern OccsTable *D_0023934C;
s32 func_001F3170(OccCond *);
s32 func_001E41B8(s32);
Chr *func_001CEE38(s32);
EvtArea *func_001E1B18(s16);
f32 func_001F35D8(f32 *, f32 *);
void func_001E4080(s16);
void func_001F3008(s16);
void func_00207828(s32, s32);
s32 func_001E20D0(s16);

void func_001F2BE8(void) {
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
                if (func_001F3170(&it->cond) == 0) {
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
                        if (func_001E41B8(it->cmds[idx].arg) != 0) {
                            break;
                        }
                        idx++;
                    } else if (it->cmds[idx].op == 3) {
                        a = it->cmds[idx].arg;
                        if (it->cmds[a].op != 0x101) {
                            idx++;
                        } else {
                            if (func_001E41B8(it->cmds[a].arg) != 0) {
                                break;
                            }
                            idx++;
                        }
                    } else if (it->cmds[idx].op == 4) {
                        e = func_001CEE38(0);
                        o = func_001E1B18(it->areaId);
                        if (e != 0 && o != 0) {
                            e->heading = (double)func_001F35D8(o->pos, e->model->pos) * 65536.0 / 360.0;
                            e->vel[0] = 0;
                            e->vel[1] = 0;
                            e->vel[2] = 0;
                        }
                        idx++;
                    } else if (it->cmds[idx].op == 0x101) {
                        func_001E4080(it->cmds[idx++].arg);
                    } else if (it->cmds[idx].op == 0x102) {
                        func_001F3008(it->cmds[idx++].arg);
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
            if ((it->flags & 0x82) == 2 && func_001F3170(&it->cond) == 1) {
                it->flags |= 0x80;
                func_001F3008(i);
            }
            a = func_001E20D0(it->areaId);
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
                    func_001F3008(i);
                } else {
                    func_001E1B18(it->areaId)->result &= ~1;
                }
            }
        }
    }
}
