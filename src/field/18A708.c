#include "common.h"
#include "field_debug.h"

void ObjSetFlagsC(void *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        *((u16 *) (((u8 *) arg0) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x32))) | arg1);
        return;
    }
    *((u16 *) (((u8 *) arg0) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x32))) & (~arg1));
}

void func_0018A730(void *arg0, s32 arg1, s32 arg2) {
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

extern char *D_00236B90[];
extern s32 D_00236BB8;
extern s32 D_00236BBC;
extern s32 D_00246640;
extern s32 D_00246644;

s32 func_001E3B08(void);
Occasion *func_001E3AA8(s32 index);
void func_001E4080(s16 index);
void func_001E40D8(s16 index);
void func_001E4128(s16 index);
s32 func_0020DD80(s16 id);
s32 func_00216C98(s32 model, s16 bone);
void ObjGetPositionC(s32 model, Vector *out);
void ObjGetRotationC(s32 model, Vector *out);
void ObjGetScaleC(s32 model, Vector *out);
void ObjGetPositionD(s32 node, Vector *out);
void ObjGetRotationD(s32 node, Vector *out);
void ObjGetScaleD(s32 node, Vector *out);

void DebugOccPage(void) {
    s32 count = func_001E3B08();
    Occasion *occasion = func_001E3AA8(D_00236BBC);
    Vector position;
    Vector followed;

    if (count <= 0) {
        return;
    }
    if (D_00236BBC >= count) {
        D_00236BBC = count - 1;
    }
    if (gFieldPad->held & 0x200) {
        if ((gFieldPad->pressed & 0x10) && D_00236BB8 > 0) {
            D_00236BB8--;
            if (D_00236BB8 < 0) {
                D_00236BB8 = 2;
            }
        } else if (gFieldPad->pressed & 0x20) {
            D_00236BB8++;
            if (D_00236BB8 >= 3) {
                D_00236BB8 = 0;
            }
        }
    }
    if (gFieldPad->held & 0x200) {
        switch (D_00236BB8) {
        case 0:
            if (gFieldPad->pressed & 0x40) {
                D_00236BBC--;
                if (D_00236BBC < 0) {
                    D_00236BBC = 0;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                D_00236BBC++;
                if (D_00236BBC >= count) {
                    D_00236BBC = count - 1;
                }
            }
            D_00246640 = 1;
            D_00246644 = 4;
            break;
        case 1:
            if (gFieldPad->held & 0x82) {
                func_001E4080(D_00236BBC);
            } else if (gFieldPad->held & 0x40) {
                func_001E4128(D_00236BBC);
            }
            D_00246640 = 1;
            D_00246644 = 5;
            break;
        case 2:
            if (gFieldPad->held & 2) {
                func_001E40D8(D_00236BBC);
            }
            D_00246640 = 1;
            D_00246644 = 6;
            break;
        }
    }
    DebugPrintf(0xA0002, STR_0023EAC0, func_001E3B08() - 1);
    DebugPuts((D_00246640 << 16) | D_00246644, STR_0023EAD0);
    DebugPrintf(0x20004, STR_0023EAD8, D_00236BBC);
    DebugPrintf(0x20003, STR_0023EAE8, (occasion->id >> 13) & 3);
    DebugPrintf(0xE0003, STR_0023EAF8, (occasion->id >> 8) & 0x1F);
    DebugPrintf(0x160003, STR_0023EB00, (u8)occasion->id);
    if (occasion->flags & 0x10) {
        DebugPuts(0x20005, STR_0023EB10);
    } else {
        DebugPuts(0x20005, STR_0023EB20);
    }
    if (occasion->flags & 0x20) {
        DebugPuts(0x20006, STR_0023EB30);
    } else {
        DebugPuts(0x20006, STR_0023EB40);
    }
    DebugPrintf(0x20007, STR_0023EB50, occasion->kind);
    DebugPrintf(0x20008, STR_0023EB60, occasion->unk1A);
    DebugPrintf(0x20009, STR_0023EB70, occasion->unk1C);
    DebugPrintf(0x160004, STR_0023EB80, D_00236B90[occasion->type]);
    DebugPrintf(0x160005, STR_0023EB90, occasion->unk0);
    if (occasion->flags & 1) {
        DebugPuts(0x160006, STR_0023EBA0);
    } else {
        DebugPuts(0x160006, STR_0023EBB0);
    }
    if (occasion->flags & 2) {
        DebugPuts(0x160007, STR_0023EBC0);
    } else {
        DebugPuts(0x160007, STR_0023EBD0);
    }
    DebugPrintf(0x160008, STR_0023EBE0, (s16)occasion->flags);
    switch (occasion->kind) {
    case 2:
    case 3:
    case 4: {
        LightData *light = (LightData *)(occasion + 1);
        s32 model = func_0020DD80(light->model);

        DebugPrintf(0x2000C, STR_0023EBF0, light->model);
        DebugPrintf(0x2000D, STR_0023EC00, light->unk2);
        DebugPrintf(0x2000E, STR_0023EC10, light->unk3C);
        DebugPrintf(0x2000F, STR_0023EC20, light->position[0], light->position[1], light->position[2]);
        DebugPrintf(0x20010, STR_0023EC48, light->target[0], light->target[1], light->target[2]);
        if (occasion->flags & 0x100) {
            s32 node = func_00216C98(model, light->bone);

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
        DebugPrintf(0x20011, STR_0023EC70, position.x, position.y, position.z);
        break;
    }
    case 11: {
        FollowData *follow = (FollowData *)(occasion + 1);
        s32 node = func_00216C98(func_0020DD80(follow->model), follow->bone);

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
        DebugPrintf(0x2000C, STR_0023EC98, follow->unk34, follow->unk36);
        DebugPrintf(0x2000D, STR_0023EC70, followed.x, followed.y, followed.z);
        break;
    }
    case 15: {
        SwingData *swing = (SwingData *)(occasion + 1);

        DebugPrintf(0x2000C, STR_0023ECB0, swing->unk24);
        DebugPrintf(0x2000D, STR_0023ECC8, swing->unk2D, swing->unk2E, swing->unk2F);
        DebugPrintf(0x2000E, STR_0023ECE8, swing->from[0] * 360.0 / 65536.0, swing->from[1] * 360.0 / 65536.0, swing->from[2] * 360.0 / 65536.0);
        DebugPrintf(0x2000F, STR_0023ED10, swing->to[0] * 360.0 / 65536.0, swing->to[1] * 360.0 / 65536.0, swing->to[2] * 360.0 / 65536.0);
        break;
    }
    case 29: {
        EventData *event = (EventData *)(occasion + 1);

        DebugPrintf(0x2000C, STR_0023ED38, event->unk8, event->unkC);
        DebugPrintf(0x2000D, STR_0023ED50, event->unkA, event->unkE);
        DebugPrintf(0x2000E, STR_0023ED68, event->unk10);
        DebugPrintf(0x2000F, STR_0023ED78, event->unk12);
        DebugPrintf(0x20010, STR_0023ED88, event->unk14);
        DebugPrintf(0x20011, STR_0023ED98, event->unk24);
        DebugPrintf(0x20012, STR_0023EDA8, event->unk34);
        DebugPrintf(0x20013, STR_0023EDB8, event->unk36);
        DebugPrintf(0x20014, STR_0023EDC8, event->unk38);
        break;
    }
    }
}
