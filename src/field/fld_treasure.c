/* The treasure chests of the map: the table, opening and taking. */
#include "common.h"
#include "slots.h"
#include "field_treasure.h"

typedef struct {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 y;
    u8 unk10[0x8];
    s32 rot;
    s32 rx;
    u8 unk20[0x4];
    f32 scale[3];
    u8 unk30[0x2];
    u16 drawFlags;
    u8 unk34[0x2];
    u8 frame;
} Part;

typedef struct {
    u8 unk0[0x18];
    s32 turn;
    u8 unk1C[0x4];
    f32 scale[3];
    u8 unk2C[0x34];
    f32 size;
} Fig;

extern s32 *FieldStaticAlloc32(s32);
extern s32 MdlPoolSelect(s32 *);
extern s32 MdlPoolReset();
extern s32 gFldTreasurePool;
extern s32 gFldTreasurePulseTimer;
extern s32 gFldTreasurePulseShrink;
extern u8 gDebugDispFlags;
extern s32 gFieldInputLock;
Part *ChrModelFindPart(void *, s32);
void FldMoveCmdGlobalAdd41(void *, s32, f32, f32, s32);
void ChrModelDraw(void *);
void ShadowDrawObj(void *, f32);
s32 SaveFlagTest(s32);
Part *ChrModelGetPartByIndex(void *, s32);

void FldTreasureAlloc(void) {
    gFldTreasureList = (FldTreasureList *)FieldStaticAlloc32(0x1000);
    gFldTreasureList->count = 0;
}

void FldTreasureClear(void) {
    MdlPoolSelect(&gFldTreasurePool);
    MdlPoolReset();
    gFldTreasureList->count = 0;
}

void FldTreasureSetCount(s32 arg0) {
    gFldTreasureList->count = arg0;
}

void *FldTreasureFindById(s16 id) {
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

/* The area of an index, or nothing when there is none. */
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
        Part *part;
        Fig *fig;

        if ((item->state & 3) != 3) {
            continue;
        }
        kind = item->kind;
        keep = item->open;
        if ((frame & 1) && kind == 3) {
            continue;
        }
        switch (kind) {
        case 3:
            fig = (Fig *)item->model;
            part = ChrModelFindPart(fig, 1);
            part->flags &= ~2;
            part->rx = (part->rx + 0x28F) & 0xFFFF;
            part = ChrModelFindPart(fig, 2);
            part->flags &= ~2;
            part->rx = (part->rx - 0x28F) & 0xFFFF;
            part = ChrModelFindPart(fig, 3);
            part->flags &= ~2;
            part->flags &= ~4;
            part->rx = (part->rx - 0x51E) & 0xFFFF;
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
        case 2:
            ((Fig *)item->model)->turn -= 0x51E;
            break;
        case 4:
            fig = (Fig *)item->model;
            fig->turn = (fig->turn - 0x28F) & 0xFFFF;
            if (item->time < 25) {
                fig->scale[0] += 0.004f;
                fig->scale[2] = fig->scale[1] = fig->scale[0];
            } else {
                fig->scale[0] -= 0.004f;
                fig->scale[2] = fig->scale[1] = fig->scale[0];
            }
            item->time++;
            if (item->time >= 50) {
                item->time = 0;
            }
            break;
        }
        if (kind == 3 && !(item->state & 4)) {
            continue;
        }
        moving = 0;
        do {
            if (kind == 3) {
                break;
            }
            if (kind == 2) {
                break;
            }
            if (kind == 4) {
                break;
            }
            if (kind == 1 && keep == 1) {
                break;
            }
            if (kind == 0 && keep == 1) {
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
                FldMoveCmdGlobalAdd41(item->model, -1, 1.0f, 0.0f, 1);
            }
        }
        ChrModelDraw(item->model);
        if (moving) {
            f32 size;

            njControl3D(0x2400);
            fig = (Fig *)item->model;
            size = fig->size;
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
    Part *p;

    for (i = 0; i < gFldTreasureList->count; i++) {
        FldTreasure *g = &gFldTreasureList->items[i];

        if (g->kind >= 2) {
            g->state = 3;
        } else if (SaveFlagTest(g->flag) != 0) {
            g->state = 0;
            switch (g->kind) {
            case 0:
                if (g->open == 1) {
                    g->state = 3;
                    p = ChrModelGetPartByIndex(g->model, 1);
                    p->flags &= ~2;
                    p->rot -= 0x4000;
                }
                break;
            case 1:
                if (g->open == 1) {
                    g->state = 3;
                    p = ChrModelGetPartByIndex(g->model, 1);
                    p->flags |= 8;
                }
                break;
            }
            g->state |= 8;
        }
    }
}

/* Plays one frame of a gimmick giving way; says whether it has finished. */
s32 FldTreasureTakeStep(FldTreasure *g, s32 t) {

    s32 kind = g->kind;
    s32 open = g->open;

    switch (kind) {
    case 0:
        if (open == 0) {
            if (t < 20) {
                Part *p = g->model;
                p->drawFlags |= 0x2000;
                p->rot += 0xE38;
                p->y += 5.0f;
                if (p->frame < 10) {
                    p->frame = 0;
                } else {
                    p->frame -= 10;
                }
                return 0;
            }
        } else {
            if (open != 1) {
                return 1;
            }
            if (t < 20) {
                Part *p = ChrModelGetPartByIndex(g->model, 1);
                p->flags &= ~2;
                if (p != 0) {
                    p->rot -= 0x333;
                }
                return 0;
            }
        }
        break;
    case 1:
        if (open == 0) {
            if (t < 20) {
                Part *p = g->model;
                p->y += 5.0f;
                p->rot += 0xE38;
                if (p->frame < 10) {
                    p->frame = 0;
                } else {
                    p->frame -= 10;
                }
                return 0;
            }
        } else {
            Part *p = ChrModelGetPartByIndex(g->model, 1);
            if (t < 20) {
                p->flags ^= 8;
                return 0;
            }
            p->flags |= 8;
            return 1;
        }
        break;
    }
    return 1;
}
