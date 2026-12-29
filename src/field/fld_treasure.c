/* The treasure chests of the map: the table, opening and taking. */
#include "common.h"
#include "slots.h"
#include "field_treasure.h"
#include "field_mdlpool.h"
#include "field_node.h"

extern s32 *FieldStaticAlloc32(s32);
extern MdlPool gFldTreasurePool;
extern s32 gFldTreasurePulseTimer;
extern s32 gFldTreasurePulseShrink;
extern u8 gDebugDispFlags;
extern s32 gFieldInputLock;
void FldMoveCmdModelFade(ChrModel *, s32, f32, f32, s32);
void ShadowDrawObj(ChrModel *, f32);
s32 SaveFlagTest(s32);

void FldTreasureAlloc(void) {
    gFldTreasureList = (FldTreasureList *)FieldStaticAlloc32(0x1000);
    gFldTreasureList->count = 0;
}

void FldTreasureClear(void) {
    MdlPoolSelect(&gFldTreasurePool);
    MdlPoolReset();
    gFldTreasureList->count = 0;
}

void FldTreasureSetCount(s32 count) {
    gFldTreasureList->count = count;
}

FldTreasure *FldTreasureFindById(s16 id) {
    s32 i;

    if (id < 0) {
        return 0;
    }
    for (i = 0; i < gFldTreasureList->count; i++) {
        if (gFldTreasureList->items[i].id == id) {
            return &gFldTreasureList->items[i];
        }
    }
    return 0;
}

/* The treasure of an index, or nothing when there is none. */
FldTreasure *FldTreasureGet(s16 id) {
    s32 n = id;

    if (id < 0) {
        return 0;
    }
    if (id >= gFldTreasureList->count) {
        return 0;
    }
    return &gFldTreasureList->items[n];
}

/* One frame of the moving parts of what lies on the floor. */
void FldTreasureUpdate(void) {
    s32 i, frame;
    f32 s;

    gFldTreasurePulseTimer++;
    if (gFldTreasurePulseTimer >= 15) {
        gFldTreasurePulseTimer = 0;
        gFldTreasurePulseShrink ^= 1;
    }
    if (!(gDebugDispFlags & 8)) {
        return;
    }
    frame = gFieldInputLock;
    for (i = 0; i < gFldTreasureList->count; i++) {
        FldTreasure *item = &gFldTreasureList->items[i];
        s32 kind, keep, moving;
        FieldNode *part;
        ChrModel *fig;

        if ((item->state & 3) != 3) {
            continue;
        }
        kind = item->kind;
        keep = item->lidded;
        if ((frame & 1) && kind == FLD_TREASURE_SWITCH) {
            continue;
        }
        switch (kind) {
        case FLD_TREASURE_SWITCH:
            fig = item->model;
            part = ChrModelFindPart(fig, 1);
            part->state &= ~FIELD_NODE_NO_ROTATE;
            part->angle[1] = (part->angle[1] + 0x28F) & 0xFFFF;
            part = ChrModelFindPart(fig, 2);
            part->state &= ~FIELD_NODE_NO_ROTATE;
            part->angle[1] = (part->angle[1] - 0x28F) & 0xFFFF;
            part = ChrModelFindPart(fig, 3);
            part->state &= ~FIELD_NODE_NO_ROTATE;
            part->state &= ~FIELD_NODE_NO_SCALE;
            part->angle[1] = (part->angle[1] - 0x51E) & 0xFFFF;
            s = part->scale[0];
            if (gFldTreasurePulseShrink == 0) {
                s += 0.006f;
            } else {
                s -= 0.006f;
            }
            part->scale[0] = s;
            part->scale[1] = s;
            part->scale[2] = s;
            break;
        case FLD_TREASURE_SPINNER:
            item->model->ang[1] -= 0x51E;
            break;
        case FLD_TREASURE_PULSING:
            fig = item->model;
            fig->ang[1] = (fig->ang[1] - 0x28F) & 0xFFFF;
            if (item->time < 25) {
                fig->scl[0] += 0.004f;
                fig->scl[2] = fig->scl[1] = fig->scl[0];
            } else {
                fig->scl[0] -= 0.004f;
                fig->scl[2] = fig->scl[1] = fig->scl[0];
            }
            item->time++;
            if (item->time >= 50) {
                item->time = 0;
            }
            break;
        }
        if (kind == FLD_TREASURE_SWITCH && !(item->state & 4)) {
            continue;
        }
        moving = 0;
        do {
            if (kind == FLD_TREASURE_SWITCH) {
                break;
            }
            if (kind == FLD_TREASURE_SPINNER) {
                break;
            }
            if (kind == FLD_TREASURE_PULSING) {
                break;
            }
            if (kind == FLD_TREASURE_GOLD && keep == 1) {
                break;
            }
            if (kind == FLD_TREASURE_CHEST && keep == 1) {
                break;
            }
            moving = 1;
        } while (0);
        if (moving) {
            item->time++;
            if (item->time >= 61) {
                item->time = 0;
            }
            if (item->time == 0 || item->time == 2) {
                FldMoveCmdModelFade(item->model, -1, 1.0f, 0.0f, 1);
            }
        }
        ChrModelDraw(item->model);
        if (moving) {
            f32 size;

            njControl3D(0x2400);
            fig = item->model;
            size = fig->radius;
            if (50.0f < size) {
                size = 50.0f;
            }
            if (size < 25.0f) {
                size = 25.0f;
            }
            ShadowDrawObj(fig, size);
            njControl3D(0);
        }
    }
}

void FldTreasureRestoreOpened(void) {
    s32 i;
    FieldNode *p;

    for (i = 0; i < gFldTreasureList->count; i++) {
        FldTreasure *g = &gFldTreasureList->items[i];

        if (g->kind >= FLD_TREASURE_SPINNER) {
            g->state = 3;
        } else if (SaveFlagTest(g->flag) != 0) {
            g->state = 0;
            switch (g->kind) {
            case FLD_TREASURE_CHEST:
                if (g->lidded == 1) {
                    g->state = 3;
                    p = ChrModelGetPartByIndex(g->model, 1);
                    p->state &= ~FIELD_NODE_NO_ROTATE;
                    p->angle[0] -= 0x4000;
                }
                break;
            case FLD_TREASURE_GOLD:
                if (g->lidded == 1) {
                    g->state = 3;
                    p = ChrModelGetPartByIndex(g->model, 1);
                    p->state |= FIELD_NODE_NO_DRAW;
                }
                break;
            }
            g->state |= 8;
        }
    }
}

/* Plays frame t of the treasure being taken; says whether it has finished. */
s32 FldTreasureTakeStep(FldTreasure *g, s32 t) {

    s32 kind = g->kind;
    s32 lidded = g->lidded;

    switch (kind) {
    case FLD_TREASURE_CHEST:
        if (lidded == 0) {
            if (t < 20) {
                ChrModel *m = g->model;
                m->attr |= 0x2000;
                m->ang[1] += 0xE38;
                m->pos[1] += 5.0f;
                if (m->alpha < 10) {
                    m->alpha = 0;
                } else {
                    m->alpha -= 10;
                }
                return 0;
            }
        } else {
            if (lidded != 1) {
                return 1;
            }
            if (t < 20) {
                FieldNode *p = ChrModelGetPartByIndex(g->model, 1);
                p->state &= ~FIELD_NODE_NO_ROTATE;
                if (p != 0) {
                    p->angle[0] -= 0x333;
                }
                return 0;
            }
        }
        break;
    case FLD_TREASURE_GOLD:
        if (lidded == 0) {
            if (t < 20) {
                ChrModel *m = g->model;
                m->pos[1] += 5.0f;
                m->ang[1] += 0xE38;
                if (m->alpha < 10) {
                    m->alpha = 0;
                } else {
                    m->alpha -= 10;
                }
                return 0;
            }
        } else {
            FieldNode *p = ChrModelGetPartByIndex(g->model, 1);
            if (t < 20) {
                p->state ^= FIELD_NODE_NO_DRAW;
                return 0;
            }
            p->state |= FIELD_NODE_NO_DRAW;
            return 1;
        }
        break;
    }
    return 1;
}
