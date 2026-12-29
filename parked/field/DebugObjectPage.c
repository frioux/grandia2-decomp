/* PARKED at score 1195: the block that reads the part's flags is placed
 * differently, and some registers. */
#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[8];
    u32 held;
    u32 unkC;
    u32 pressed;
} DebugPad;
extern DebugPad *gFieldPad;
extern s32 gDebugPage;

inline static u64 DebugFlagBit(u64 v, s32 n) {
    return (v >> n) & 1;
}
typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct  {
    s32 x;
    s32 y;
    s32 z;
} Angle3;
typedef struct  {
    u8 pad0[2];
    s16 unk2;
    s32 flags;
    Vec3 pos;
    Angle3 rot;
    Vec3 scale;
    u8 pad2C[4];
    u16 unk30;
    u16 unk32;
    u8 pad34[2];
    u8 unk36;
    u8 pad37[0x1D];
    Vec3 unk54;
    f32 unk60;
} DebugObject;
typedef struct  {
    u8 pad0[8];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
} DebugMotion;
typedef struct  {
    u8 pad0[2];
    s16 unk2;
    s32 flags;
    DebugMotion *motion;
    Vec3 pos;
    Angle3 rot;
    Vec3 scale;
    u8 pad30[8];
    u16 unk38;
} DebugPart;
extern s32 gDebugObjectCursor;
extern s32 gDebugObjectKind;
extern s32 gDebugObjectNumber;
extern s32 gDebugObjectPart;
extern s32 gDebugObjectCursorLine;
extern s32 gDebugObjectShown;
extern s32 gDebugObjectPartShown;
extern s32 D_00236ADC;
extern s32 D_00236AE0;
extern char *gDebugObjectKindNames[];
extern char *gDebugObjectShownNames[];
extern s8 D_00239802;
extern s8 D_00239803;

DebugObject *DebugFindModel(s32 kind, s32 id);
DebugPart *ChrModelGetPartByIndex(DebugObject *object, s32 index);
void DbgDrawBox(Vec3 *pos, Vec3 *size, s32 color);

void DebugObjectPage(void) {
    DebugObject *object;
    DebugPart *part;
    s32 reset;
    s32 resetPart;
    reset = 0;
    resetPart = 0;
    D_00236ADC = D_00239802;
    D_00236AE0 = D_00239803;
    njPrint(0xA0002, STR_0023D710);
    object = DebugFindModel(gDebugObjectKind, gDebugObjectNumber);
    if (object != ((void *) 0)) {
        part = ChrModelGetPartByIndex(object, gDebugObjectPart);
        gDebugObjectPartShown = 0;
        if (part != ((void *) 0)) {
            gDebugObjectPartShown = 1;
            if (part->flags & 8) {
                gDebugObjectPartShown = 0;
            }
        }
    }
    do {
        if (object == ((void *) 0)) {
            part = (void *) 0;
        } else {
            do {
            }
            while (0);
            if (object->flags & 8) {
                gDebugObjectShown = 0;
            } else {
                do {
                }
                while (0);
                gDebugObjectShown = 1;
            }
            do {
            }
            while (0);
            part = ChrModelGetPartByIndex(object, gDebugObjectPart);
            if (part != ((void *) 0)) {
                if (part->flags & 8) {
                    gDebugObjectPartShown = 0;
                } else {
                    gDebugObjectPartShown = 1;
                }
            }
        }
    }
    while (0);
    do {
    }
    while (0);
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            do {
            }
            while (0);
            gDebugObjectCursor--;
        }
        if (gFieldPad->pressed & 0x20) {
            gDebugObjectCursor++;
        }
        if (gDebugObjectCursor >= 9) {
            gDebugObjectCursor = 0;
        }
        if (gDebugObjectCursor < 0) {
            gDebugObjectCursor = 8;
        }
        if ((gDebugObjectCursor >= 4) && (part == ((void *) 0))) {
            gDebugObjectCursor = 3;
        }
        if ((gDebugObjectCursor >= 2) && (object == ((void *) 0))) {
            gDebugObjectCursor = 1;
        }
        switch (gDebugObjectCursor) {
            case 0: {
                u32 pressed;
                gDebugObjectCursorLine = 0;
                pressed = gFieldPad->pressed;
                if (pressed & 0x40) {
                    reset = 1;
                    do {
                        resetPart = 1;
                    }
                    while (0);
                    gDebugObjectKind--;
                }
                if (pressed & 0x80) {
                    reset = 1;
                    resetPart = 1;
                    gDebugObjectKind++;
                }
                if (gDebugObjectKind < 0) {
                    gDebugObjectKind = 0;
                }
                if (gDebugObjectKind >= 4) {
                    gDebugObjectKind = 3;
                }
                break;
            }
            case 1: {
                u32 pressed = gFieldPad->pressed;
                gDebugObjectCursorLine = 1;
                if (pressed & 0x40) {
                    reset = 1;
                    resetPart = 1;
                    gDebugObjectNumber--;
                }
                if (pressed & 0x80) {
                    reset = 1;
                    resetPart = 1;
                    gDebugObjectNumber++;
                }
                if (gDebugObjectNumber < 0) {
                    gDebugObjectNumber = 0;
                }
                break;
            }
            case 2:
                gDebugObjectCursorLine = 2;
                if ((object != ((void *) 0)) && (gFieldPad->pressed & 0xC0)) {
                gDebugObjectShown = (~gDebugObjectShown) & 1;
            }
                break;
            case 3:
                gDebugObjectCursorLine = 7;
                if (gFieldPad->pressed & 0x40) {
                resetPart = 1;
                gDebugObjectPart--;
            }
                if (gFieldPad->pressed & 0x80) {
                if (part != ((void *) 0)) {
                    resetPart = 1;
                    gDebugObjectPart++;
                }
            }
                if (gDebugObjectPart < 0) {
                gDebugObjectPart = 0;
            }
                break;
            case 4:
                gDebugObjectCursorLine = 8;
                if ((part != ((void *) 0)) && (gFieldPad->pressed & 0xC0)) {
                gDebugObjectPartShown = (~gDebugObjectPartShown) & 1;
            }
                break;
        }
    }
    object = DebugFindModel(gDebugObjectKind, gDebugObjectNumber);
    if (object != ((void *) 0)) {
        part = ChrModelGetPartByIndex(object, gDebugObjectPart);
    } else {
        part = (void *) 0;
    }
    do {
    }
    while (0);
    if (reset && (object != ((void *) 0))) {
        gDebugObjectShown = 1;
        if (object->flags & 8) {
            gDebugObjectShown = 0;
        }
    }
    if (resetPart && (part != ((void *) 0))) {
        gDebugObjectPartShown = 1;
        if (part->flags & 8) {
            gDebugObjectPartShown = 0;
        }
    }
    njPrintC((gDebugObjectCursorLine + 4) | 0x10000, STR_0023D720);
    njPrint(0x20004, STR_0023D728, gDebugObjectKindNames[gDebugObjectKind]);
    njPrint(0x20005, STR_0023D738, gDebugObjectNumber);
    if (object != ((void *) 0)) {
        if (gDebugObjectShown != 0) {
            object->flags &= ~8;
        } else {
            object->flags |= 8;
        }
        njPrint(0x20006, STR_0023D748, gDebugObjectShownNames[gDebugObjectShown]);
        njPrint(0x20007, STR_0023D758, object->unk30);
        if (gDebugObjectCursor < 3) {
            njPrint(0x140005, STR_0023D768, object->unk2);
            njPrint(0x140006, STR_0023D778, object->pos.x, object->pos.y, object->pos.z);
            njPrint(0x140007, STR_0023D798, (object->rot.x * 360.0) / 65536.0, (object->rot.y * 360.0) / 65536.0, (object->rot.z * 360.0) / 65536.0);
            njPrint(0x140008, STR_0023D7B8, object->scale.x, object->scale.y, object->scale.z);
            njPrint(0x140009, STR_0023D7D8, object->flags);
            njPrint(0x14000A, STR_0023D7E8, object->unk32);
            njPrint(0x14000B, STR_0023D7F8, object->unk54.x);
            njPrint(0x14000C, STR_0023D808, object->unk54.y);
            njPrint(0x14000D, STR_0023D818, object->unk54.z);
            njPrint(0x14000E, STR_0023D828, object->unk60);
            njPrint(0x14000F, STR_0023D838, object->unk36);
        }
        njPrint(0x2000B, STR_0023D848, gDebugObjectPart);
        if (part != ((void *) 0)) {
            Vec3 size;
            Angle3 offset;
            if (gDebugObjectPartShown != 0) {
                part->flags &= 0xFFFFFFF7;
            } else {
                part->flags |= 8;
            }
            njPrint(0x2000C, STR_0023D748, gDebugObjectShownNames[gDebugObjectPartShown]);
            if (gDebugObjectCursor >= 3) {
                njPrint(0x140005, STR_0023D768, part->unk2);
                njPrint(0x140006, STR_0023D858, part->pos.x, part->pos.y, part->pos.z);
                njPrint(0x140007, STR_0023D878, (part->rot.x * 360.0) / 65536.0, (part->rot.y * 360.0) / 65536.0, (part->rot.z * 360.0) / 65536.0);
                njPrint(0x140008, STR_0023D898, part->scale.x, part->scale.y, part->scale.z);
                njPrint(0x140009, STR_0023D8B8, part->flags);
                njPrint(0x14000A, STR_0023D8C8, part->unk38);
                {
                    DebugMotion *motion = part->motion;
                    if (motion != ((void *) 0)) {
                        njPrint(0x14000B, STR_0023D8D8, motion->unk8);
                        njPrint(0x14000C, STR_0023D8E8, motion->unkC);
                        njPrint(0x14000D, STR_0023D8F8, motion->unk10);
                        njPrint(0x14000E, STR_0023D908, motion->unk14);
                    }
                }
            }
            {
                f32 f = object->unk60 * 2.0f;
                size.x = f;
                size.y = f;
                size.z = f;
            }
            offset.z = (offset.y = (offset.x = 0));
            (*((void (**)(void)) njPushMatrixExSlot))();
            (*((void (**)(Vec3 *)) njTranslateVSlot))(&object->pos);
            (*((void (**)(Angle3 *, s32)) njRotateExSlot))(&object->rot, 0);
            DbgDrawBox(&object->unk54, &size, 0xFFC0C0C0);
            njPopMatrixEx();
        }
    }
}
