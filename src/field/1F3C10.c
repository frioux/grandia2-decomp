#include "common.h"
#include "slots.h"

typedef struct Part {
    u8 pad0[4];
    u32 flags;
    u8 pad8[0x14];
    s32 rx;
    u8 pad20[4];
    f32 scale[3];
} Part;

typedef struct Fig {
    u8 pad0[0x18];
    s32 turn;
    u8 pad1C[4];
    f32 scale[3];
    u8 pad2C[0x34];
    f32 size;
} Fig;

typedef struct Item {
    u8 pad0[4];
    s8 kind;
    s8 keep;
    u8 pad6[2];
    u16 state;
    s16 time;
    u8 padC[4];
    u8 *model;
    u8 pad14[8];
} Item;

typedef struct Items {
    s32 count;
    Item items[1];
} Items;

extern s32 gFldTreasurePulseTimer;
extern s32 gFldTreasurePulseShrink;
extern u8 gDebugDispFlags;
extern s32 gFieldInputLock;
extern Items *gFldTreasureList;

Part *ChrModelFindPart(void *, s32);
void FldMoveCmdGlobalAdd41(void *, s32, f32, f32, s32);
void ChrModelDraw(void *);
void ShadowDrawObj(void *, f32);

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
        Item *item = &gFldTreasureList->items[i];
        s32 kind, keep, moving;
        Part *part;
        Fig *fig;

        if ((item->state & 3) != 3) {
            continue;
        }
        kind = item->kind;
        keep = item->keep;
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
