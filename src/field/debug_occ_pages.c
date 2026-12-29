/*
 * Debug pages for the two kinds of occasion object.
 */
#include "common.h"
#include "field_obj.h"
#include "field_debug.h"

typedef struct {
    f32 x, y, z, w;
} Vector;

typedef struct {
    s16 count;
    s16 status;
    u16 id; /* category << 13 | group << 8 | index */
    u8 pad6[0x16 - 6];
    u16 attr;
    s16 type;
    u16 firstWait;
    u16 beginWait;
    u8 pad1E[2];
} Occasion;

typedef struct {
    u8 pad0[2];
    s16 method;
    s16 target;
    s16 part;
    u8 pad8[0x24 - 8];
    f32 begin[3];
    f32 delta[3];
    s16 progress;
} TweenParams;

typedef struct {
    s16 target;
    s16 part;
    u8 pad4[2];
    s16 axis;
    u8 pad8[0x34 - 8];
    s16 progress[2];
} FollowParams;

typedef struct {
    u8 pad0[0x24];
    s32 decay;
    u8 pad28[0x2D - 0x28];
    s8 dir[3];
    s32 speed[3];
    s32 angle[3];
} SwingParams;

typedef struct {
    u8 pad0[8];
    s16 alpha0;
    s16 count0;
    s16 alpha1;
    s16 count1;
    s16 halfWait;
    s16 endWait;
    s16 begin;
    u8 pad16[0x24 - 0x16];
    s16 end;
    u8 pad26[0x34 - 0x26];
    s16 status;
    s16 progress;
    s16 delta;
} PulseParams;

typedef struct {
    s8 status;
    u8 pad1;
    u16 id; /* category << 13 | group << 8 | index */
    s16 count;
    u16 attr;
} OccsEntry;

extern char *gDebugOccKindNames[];
extern s32 gDebugOccCursor;
extern s32 gDebugOccIndex;
extern s32 gDebugOccCursorColumn;
extern s32 gDebugOccCursorLine;
extern char gDebugOccCursorMark[];
extern char gDebugOccGroupFormat[];
extern char gDebugOccNumberFormat[];
extern char gDebugOccKindFormat[];
extern char gDebugOccValueFormat[];
extern char gDebugOccFlag1SetText[];
extern char gDebugOccFlag1ClearText[];
extern char gDebugOccFlag2SetText[];
extern char gDebugOccFlag2ClearText[];
extern char gDebugOccFlagsFormat[];
extern s32 gDebugOccsCursor;     /* row */
extern s32 gDebugOccsIndex;     /* entry shown */
extern s32 gDebugOccsCursorColumn;     /* cursor line */
extern s32 gDebugOccsCursorLine;     /* and column */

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
extern OccsEntry *OccsGet(s32);
extern s32 OccsGetCount(void);
extern void OccsWake(s16);
extern void OccsSleep(s16);

/* sets or clears bits of a model's attributes */
void ObjSetFlagsC(FieldModel *model, s32 bits, s32 on) {
    if (on != 0) {
        model->flags |= bits;
        return;
    }
    model->flags &= ~bits;
}

void ObjSetMotionFlagsC(FieldModel *model, s32 bits, s32 on) {
    if (on != 0) {
        model->motion |= bits;
        return;
    }
    model->motion &= ~bits;
}

/* the OCC page: one map object, its state and the parameters of its type */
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
    if (occasion->attr & 0x10) {
        njPrintC(0x20005, STR_0023EB10);
    } else {
        njPrintC(0x20005, STR_0023EB20);
    }
    if (occasion->attr & 0x20) {
        njPrintC(0x20006, STR_0023EB30);
    } else {
        njPrintC(0x20006, STR_0023EB40);
    }
    njPrint(0x20007, STR_0023EB50, occasion->type);
    njPrint(0x20008, STR_0023EB60, occasion->firstWait);
    njPrint(0x20009, STR_0023EB70, occasion->beginWait);
    njPrint(0x160004, STR_0023EB80, gDebugOccKindNames[occasion->status]);
    njPrint(0x160005, STR_0023EB90, occasion->count);
    if (occasion->attr & 1) {
        njPrintC(0x160006, STR_0023EBA0);
    } else {
        njPrintC(0x160006, STR_0023EBB0);
    }
    if (occasion->attr & 2) {
        njPrintC(0x160007, STR_0023EBC0);
    } else {
        njPrintC(0x160007, STR_0023EBD0);
    }
    njPrint(0x160008, STR_0023EBE0, (s16)occasion->attr);
    switch (occasion->type) {
    case 2:
    case 3:
    case 4: {
        TweenParams *tween = (TweenParams *)(occasion + 1);
        s32 model = FldObjGet(tween->target);

        njPrint(0x2000C, STR_0023EBF0, tween->target);
        njPrint(0x2000D, STR_0023EC00, tween->method);
        njPrint(0x2000E, STR_0023EC10, tween->progress);
        njPrint(0x2000F, STR_0023EC20, tween->begin[0], tween->begin[1], tween->begin[2]);
        njPrint(0x20010, STR_0023EC48, tween->delta[0], tween->delta[1], tween->delta[2]);
        if (occasion->attr & 0x100) {
            s32 node = ChrModelFindPart(model, tween->part);

            switch (occasion->type) {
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
            switch (occasion->type) {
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
        FollowParams *follow = (FollowParams *)(occasion + 1);
        s32 node = ChrModelFindPart(FldObjGet(follow->target), follow->part);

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
        njPrint(0x2000C, STR_0023EC98, follow->progress[0], follow->progress[1]);
        njPrint(0x2000D, STR_0023EC70, followed.x, followed.y, followed.z);
        break;
    }
    case 15: {
        SwingParams *swing = (SwingParams *)(occasion + 1);

        njPrint(0x2000C, STR_0023ECB0, swing->decay);
        njPrint(0x2000D, STR_0023ECC8, swing->dir[0], swing->dir[1], swing->dir[2]);
        njPrint(0x2000E, STR_0023ECE8, swing->speed[0] * 360.0 / 65536.0, swing->speed[1] * 360.0 / 65536.0, swing->speed[2] * 360.0 / 65536.0);
        njPrint(0x2000F, STR_0023ED10, swing->angle[0] * 360.0 / 65536.0, swing->angle[1] * 360.0 / 65536.0, swing->angle[2] * 360.0 / 65536.0);
        break;
    }
    case 29: {
        PulseParams *pulse = (PulseParams *)(occasion + 1);

        njPrint(0x2000C, STR_0023ED38, pulse->alpha0, pulse->alpha1);
        njPrint(0x2000D, STR_0023ED50, pulse->count0, pulse->count1);
        njPrint(0x2000E, STR_0023ED68, pulse->halfWait);
        njPrint(0x2000F, STR_0023ED78, pulse->endWait);
        njPrint(0x20010, STR_0023ED88, pulse->begin);
        njPrint(0x20011, STR_0023ED98, pulse->end);
        njPrint(0x20012, STR_0023EDA8, pulse->status);
        njPrint(0x20013, STR_0023EDB8, pulse->progress);
        njPrint(0x20014, STR_0023EDC8, pulse->delta);
        break;
    }
    }
}

/* "OCCS": shows one occlusion entry and switches it */
void DebugOccsPage(void) {
    OccsEntry *entry;
    s32 count;

    count = OccsGetCount();
    if (count > 0) {
        if (gDebugOccsIndex >= count) {
            gDebugOccsIndex = count - 1;
        }
        entry = OccsGet(gDebugOccsIndex);
        if (gFieldPad->held & PAD_Y) {
            if ((gFieldPad->pressed & PAD_UP) && gDebugOccsCursor > 0) {
                gDebugOccsCursor -= 1;
                if (gDebugOccsCursor < 0) {
                    gDebugOccsCursor = 2;
                }
            } else if (gFieldPad->pressed & PAD_DOWN) {
                gDebugOccsCursor += 1;
                if (gDebugOccsCursor >= 3) {
                    gDebugOccsCursor = 0;
                }
            }
            if (gFieldPad->held & PAD_Y) {
                switch (gDebugOccsCursor) {
                case 0:
                    if (gFieldPad->pressed & PAD_LEFT) {
                        gDebugOccsIndex -= 1;
                        if (gDebugOccsIndex < 0) {
                            gDebugOccsIndex = 0;
                        }
                    }
                    if (gFieldPad->pressed & PAD_RIGHT) {
                        gDebugOccsIndex += 1;
                        if (gDebugOccsIndex >= count) {
                            gDebugOccsIndex = count - 1;
                        }
                    }
                    gDebugOccsCursorColumn = 1;
                    gDebugOccsCursorLine = 4;
                    break;
                case 1:
                    if (gFieldPad->held & (PAD_B | PAD_RIGHT)) {
                        OccsWake(gDebugOccsIndex);
                    } else if (gFieldPad->held & PAD_LEFT) {
                        OccsSleep(gDebugOccsIndex);
                    }
                    gDebugOccsCursorColumn = 1;
                    gDebugOccsCursorLine = 5;
                    break;
                case 2:
                    if (gFieldPad->held & PAD_B) {
                        OccStopLoop(gDebugOccsIndex);
                    }
                    gDebugOccsCursorColumn = 1;
                    gDebugOccsCursorLine = 6;
                    break;
                }
            }
        }
        njPrint(0xA0002, STR_0023EE58, count - 1);
        njPrintC((gDebugOccsCursorColumn << 16) | gDebugOccsCursorLine, gDebugOccCursorMark);
        njPrint(0x20004, STR_0023EE68, gDebugOccsIndex);
        njPrint(0x20003, STR_0023EE78, (entry->id >> 13) & 3);
        njPrint(0xE0003, gDebugOccGroupFormat, (entry->id >> 8) & 0x1F);
        njPrint(0x160003, gDebugOccNumberFormat, (u8)entry->id);
        if (entry->attr & 0x10) {
            njPrintC(0x20005, STR_0023EE88);
        } else {
            njPrintC(0x20005, STR_0023EE98);
        }
        if (entry->attr & 0x20) {
            njPrintC(0x20006, STR_0023EEB0);
        } else {
            njPrintC(0x20006, STR_0023EEC0);
        }
        njPrint(0x160004, gDebugOccKindFormat, gDebugOccKindNames[entry->status]);
        njPrint(0x160005, gDebugOccValueFormat, entry->count);
        if (entry->attr & 1) {
            njPrintC(0x160006, gDebugOccFlag1SetText);
        } else {
            njPrintC(0x160006, gDebugOccFlag1ClearText);
        }
        if (entry->attr & 2) {
            njPrintC(0x160007, gDebugOccFlag2SetText);
        } else {
            njPrintC(0x160007, gDebugOccFlag2ClearText);
        }
        njPrint(0x160008, gDebugOccFlagsFormat, (s16)entry->attr);
    }
}
