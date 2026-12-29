#include "common.h"
#include "field_debug.h"

void ObjSetFlagsC(void *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        *((u16 *) (((u8 *) arg0) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x32))) | arg1);
        return;
    }
    *((u16 *) (((u8 *) arg0) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x32))) & (~arg1));
}

void ObjSetMotionFlagsC(void *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        *((u16 *) (((u8 *) arg0) + 0x38)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x38))) | arg1);
        return;
    }
    *((u16 *) (((u8 *) arg0) + 0x38)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x38))) & (~arg1));
}

typedef struct {
    f32 x, y, z, w;
} Vector;

typedef struct {
    s16 unk0;
    s16 type;
    u16 id;
    u8 pad6[0x16 - 6];
    u16 flags;
    s16 kind;
    u16 unk1A;
    u16 unk1C;
    u8 pad1E[2];
} Occasion;

typedef struct {
    u8 pad0[2];
    s16 unk2;
    s16 model;
    s16 bone;
    u8 pad8[0x24 - 8];
    f32 position[3];
    f32 target[3];
    s16 unk3C;
} LightData;

typedef struct {
    s16 model;
    s16 bone;
    u8 pad4[2];
    s16 axis;
    u8 pad8[0x34 - 8];
    s16 unk34;
    s16 unk36;
} FollowData;

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    u8 pad28[0x2D - 0x28];
    s8 unk2D;
    s8 unk2E;
    s8 unk2F;
    s32 from[3];
    s32 to[3];
} SwingData;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 pad16[0x24 - 0x16];
    s16 unk24;
    u8 pad26[0x34 - 0x26];
    s16 unk34;
    s16 unk36;
    s16 unk38;
} EventData;

extern char *gDebugOccKindNames[];
extern s32 gDebugOccCursor;
extern s32 gDebugOccIndex;
extern s32 gDebugOccCursorColumn;
extern s32 gDebugOccCursorLine;

s32 OccGetCount(void);
Occasion *OccGet(s32 index);
void OccWake(s16 index);
void OccStopLoop(s16 index);
void OccSleep(s16 index);
s32 FldObjGet(s16 id);
s32 ChrModelFindPart(s32 model, s16 bone);
void ObjGetPositionC(s32 model, Vector *out);
void ObjGetRotationC(s32 model, Vector *out);
void ObjGetScaleC(s32 model, Vector *out);
void ObjGetPositionD(s32 node, Vector *out);
void ObjGetRotationD(s32 node, Vector *out);
void ObjGetScaleD(s32 node, Vector *out);

void DebugOccPage(void) {
    s32 count = OccGetCount();
    Occasion *occasion = OccGet(gDebugOccIndex);
    Vector position;
    Vector followed;

    if (count <= 0) {
        return;
    }
    if (gDebugOccIndex >= count) {
        gDebugOccIndex = count - 1;
    }
    if (gFieldPad->held & PAD_Y) {
        if ((gFieldPad->pressed & PAD_UP) && gDebugOccCursor > 0) {
            gDebugOccCursor--;
            if (gDebugOccCursor < 0) {
                gDebugOccCursor = 2;
            }
        } else if (gFieldPad->pressed & PAD_DOWN) {
            gDebugOccCursor++;
            if (gDebugOccCursor >= 3) {
                gDebugOccCursor = 0;
            }
        }
    }
    if (gFieldPad->held & PAD_Y) {
        switch (gDebugOccCursor) {
        case 0:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugOccIndex--;
                if (gDebugOccIndex < 0) {
                    gDebugOccIndex = 0;
                }
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugOccIndex++;
                if (gDebugOccIndex >= count) {
                    gDebugOccIndex = count - 1;
                }
            }
            gDebugOccCursorColumn = 1;
            gDebugOccCursorLine = 4;
            break;
        case 1:
            if (gFieldPad->held & (PAD_B | PAD_RIGHT)) {
                OccWake(gDebugOccIndex);
            } else if (gFieldPad->held & PAD_LEFT) {
                OccSleep(gDebugOccIndex);
            }
            gDebugOccCursorColumn = 1;
            gDebugOccCursorLine = 5;
            break;
        case 2:
            if (gFieldPad->held & PAD_B) {
                OccStopLoop(gDebugOccIndex);
            }
            gDebugOccCursorColumn = 1;
            gDebugOccCursorLine = 6;
            break;
        }
    }
    njPrint(0xA0002, STR_0023EAC0, OccGetCount() - 1);
    njPrintC((gDebugOccCursorColumn << 16) | gDebugOccCursorLine, STR_0023EAD0);
    njPrint(0x20004, STR_0023EAD8, gDebugOccIndex);
    njPrint(0x20003, STR_0023EAE8, (occasion->id >> 13) & 3);
    njPrint(0xE0003, STR_0023EAF8, (occasion->id >> 8) & 0x1F);
    njPrint(0x160003, STR_0023EB00, (u8)occasion->id);
    if (occasion->flags & 0x10) {
        njPrintC(0x20005, STR_0023EB10);
    } else {
        njPrintC(0x20005, STR_0023EB20);
    }
    if (occasion->flags & 0x20) {
        njPrintC(0x20006, STR_0023EB30);
    } else {
        njPrintC(0x20006, STR_0023EB40);
    }
    njPrint(0x20007, STR_0023EB50, occasion->kind);
    njPrint(0x20008, STR_0023EB60, occasion->unk1A);
    njPrint(0x20009, STR_0023EB70, occasion->unk1C);
    njPrint(0x160004, STR_0023EB80, gDebugOccKindNames[occasion->type]);
    njPrint(0x160005, STR_0023EB90, occasion->unk0);
    if (occasion->flags & 1) {
        njPrintC(0x160006, STR_0023EBA0);
    } else {
        njPrintC(0x160006, STR_0023EBB0);
    }
    if (occasion->flags & 2) {
        njPrintC(0x160007, STR_0023EBC0);
    } else {
        njPrintC(0x160007, STR_0023EBD0);
    }
    njPrint(0x160008, STR_0023EBE0, (s16)occasion->flags);
    switch (occasion->kind) {
    case 2:
    case 3:
    case 4: {
        LightData *light = (LightData *)(occasion + 1);
        s32 model = FldObjGet(light->model);

        njPrint(0x2000C, STR_0023EBF0, light->model);
        njPrint(0x2000D, STR_0023EC00, light->unk2);
        njPrint(0x2000E, STR_0023EC10, light->unk3C);
        njPrint(0x2000F, STR_0023EC20, light->position[0], light->position[1], light->position[2]);
        njPrint(0x20010, STR_0023EC48, light->target[0], light->target[1], light->target[2]);
        if (occasion->flags & 0x100) {
            s32 node = ChrModelFindPart(model, light->bone);

            switch (occasion->kind) {
            case 2:
                ObjGetPositionD(node, &position);
                break;
            case 3:
                ObjGetRotationD(node, &position);
                break;
            case 4:
                ObjGetScaleD(node, &position);
                break;
            }
        } else {
            switch (occasion->kind) {
            case 2:
                ObjGetPositionC(model, &position);
                break;
            case 3:
                ObjGetRotationC(model, &position);
                break;
            case 4:
                ObjGetScaleC(model, &position);
                break;
            }
        }
        njPrint(0x20011, STR_0023EC70, position.x, position.y, position.z);
        break;
    }
    case 11: {
        FollowData *follow = (FollowData *)(occasion + 1);
        s32 node = ChrModelFindPart(FldObjGet(follow->model), follow->bone);

        switch (follow->axis) {
        case 0:
            ObjGetRotationD(node, &followed);
            break;
        case 1:
            ObjGetPositionD(node, &followed);
            break;
        case 2:
            ObjGetScaleD(node, &followed);
            break;
        }
        njPrint(0x2000C, STR_0023EC98, follow->unk34, follow->unk36);
        njPrint(0x2000D, STR_0023EC70, followed.x, followed.y, followed.z);
        break;
    }
    case 15: {
        SwingData *swing = (SwingData *)(occasion + 1);

        njPrint(0x2000C, STR_0023ECB0, swing->unk24);
        njPrint(0x2000D, STR_0023ECC8, swing->unk2D, swing->unk2E, swing->unk2F);
        njPrint(0x2000E, STR_0023ECE8, swing->from[0] * 360.0 / 65536.0, swing->from[1] * 360.0 / 65536.0, swing->from[2] * 360.0 / 65536.0);
        njPrint(0x2000F, STR_0023ED10, swing->to[0] * 360.0 / 65536.0, swing->to[1] * 360.0 / 65536.0, swing->to[2] * 360.0 / 65536.0);
        break;
    }
    case 29: {
        EventData *event = (EventData *)(occasion + 1);

        njPrint(0x2000C, STR_0023ED38, event->unk8, event->unkC);
        njPrint(0x2000D, STR_0023ED50, event->unkA, event->unkE);
        njPrint(0x2000E, STR_0023ED68, event->unk10);
        njPrint(0x2000F, STR_0023ED78, event->unk12);
        njPrint(0x20010, STR_0023ED88, event->unk14);
        njPrint(0x20011, STR_0023ED98, event->unk24);
        njPrint(0x20012, STR_0023EDA8, event->unk34);
        njPrint(0x20013, STR_0023EDB8, event->unk36);
        njPrint(0x20014, STR_0023EDC8, event->unk38);
        break;
    }
    }
}
