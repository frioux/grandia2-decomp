/* PARKED at score 1195: the block that reads the part's flags is placed
 * differently, and some registers. */
#include "common.h"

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
extern s32 D_00236AC0;
extern s32 D_00236AC4;
extern s32 D_00236AC8;
extern s32 D_00236ACC;
extern s32 D_00236AD0;
extern s32 D_00236AD4;
extern s32 D_00236AD8;
extern s32 D_00236ADC;
extern s32 D_00236AE0;
extern char *D_00236AE8[];
extern char *D_00236AF8[];
extern s8 D_00239802;
extern s8 D_00239803;

DebugObject *DebugFindModel(s32 kind, s32 id);
DebugPart *func_0021C850(DebugObject *object, s32 index);
void func_00232880(Vec3 *pos, Vec3 *size, s32 color);

void DebugObjectPage(void) {
    DebugObject *object;
    DebugPart *part;
    s32 reset;
    s32 resetPart;
    reset = 0;
    resetPart = 0;
    D_00236ADC = D_00239802;
    D_00236AE0 = D_00239803;
    (*((void (**)(s32, const char *, ...)) 0x100810))(0xA0002, STR_0023D710);
    object = DebugFindModel(D_00236AC4, D_00236AC8);
    if (object != ((void *) 0)) {
        part = func_0021C850(object, D_00236ACC);
        D_00236AD8 = 0;
        if (part != ((void *) 0)) {
            D_00236AD8 = 1;
            if (part->flags & 8) {
                D_00236AD8 = 0;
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
                D_00236AD4 = 0;
            } else {
                do {
                }
                while (0);
                D_00236AD4 = 1;
            }
            do {
            }
            while (0);
            part = func_0021C850(object, D_00236ACC);
            if (part != ((void *) 0)) {
                if (part->flags & 8) {
                    D_00236AD8 = 0;
                } else {
                    D_00236AD8 = 1;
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
            D_00236AC0--;
        }
        if (gFieldPad->pressed & 0x20) {
            D_00236AC0++;
        }
        if (D_00236AC0 >= 9) {
            D_00236AC0 = 0;
        }
        if (D_00236AC0 < 0) {
            D_00236AC0 = 8;
        }
        if ((D_00236AC0 >= 4) && (part == ((void *) 0))) {
            D_00236AC0 = 3;
        }
        if ((D_00236AC0 >= 2) && (object == ((void *) 0))) {
            D_00236AC0 = 1;
        }
        switch (D_00236AC0) {
            case 0: {
                u32 pressed;
                D_00236AD0 = 0;
                pressed = gFieldPad->pressed;
                if (pressed & 0x40) {
                    reset = 1;
                    do {
                        resetPart = 1;
                    }
                    while (0);
                    D_00236AC4--;
                }
                if (pressed & 0x80) {
                    reset = 1;
                    resetPart = 1;
                    D_00236AC4++;
                }
                if (D_00236AC4 < 0) {
                    D_00236AC4 = 0;
                }
                if (D_00236AC4 >= 4) {
                    D_00236AC4 = 3;
                }
                break;
            }
            case 1: {
                u32 pressed = gFieldPad->pressed;
                D_00236AD0 = 1;
                if (pressed & 0x40) {
                    reset = 1;
                    resetPart = 1;
                    D_00236AC8--;
                }
                if (pressed & 0x80) {
                    reset = 1;
                    resetPart = 1;
                    D_00236AC8++;
                }
                if (D_00236AC8 < 0) {
                    D_00236AC8 = 0;
                }
                break;
            }
            case 2:
                D_00236AD0 = 2;
                if ((object != ((void *) 0)) && (gFieldPad->pressed & 0xC0)) {
                D_00236AD4 = (~D_00236AD4) & 1;
            }
                break;
            case 3:
                D_00236AD0 = 7;
                if (gFieldPad->pressed & 0x40) {
                resetPart = 1;
                D_00236ACC--;
            }
                if (gFieldPad->pressed & 0x80) {
                if (part != ((void *) 0)) {
                    resetPart = 1;
                    D_00236ACC++;
                }
            }
                if (D_00236ACC < 0) {
                D_00236ACC = 0;
            }
                break;
            case 4:
                D_00236AD0 = 8;
                if ((part != ((void *) 0)) && (gFieldPad->pressed & 0xC0)) {
                D_00236AD8 = (~D_00236AD8) & 1;
            }
                break;
        }
    }
    object = DebugFindModel(D_00236AC4, D_00236AC8);
    if (object != ((void *) 0)) {
        part = func_0021C850(object, D_00236ACC);
    } else {
        part = (void *) 0;
    }
    do {
    }
    while (0);
    if (reset && (object != ((void *) 0))) {
        D_00236AD4 = 1;
        if (object->flags & 8) {
            D_00236AD4 = 0;
        }
    }
    if (resetPart && (part != ((void *) 0))) {
        D_00236AD8 = 1;
        if (part->flags & 8) {
            D_00236AD8 = 0;
        }
    }
    (*((void (**)(s32, const char *)) 0x100818))((D_00236AD0 + 4) | 0x10000, STR_0023D720);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20004, STR_0023D728, D_00236AE8[D_00236AC4]);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x20005, STR_0023D738, D_00236AC8);
    if (object != ((void *) 0)) {
        if (D_00236AD4 != 0) {
            object->flags &= ~8;
        } else {
            object->flags |= 8;
        }
        (*((void (**)(s32, const char *, ...)) 0x100810))(0x20006, STR_0023D748, D_00236AF8[D_00236AD4]);
        (*((void (**)(s32, const char *, ...)) 0x100810))(0x20007, STR_0023D758, object->unk30);
        if (D_00236AC0 < 3) {
            (*((void (**)(s32, const char *, ...)) 0x100810))(0x140005, STR_0023D768, object->unk2);
            (*((void (**)(s32, const char *, ...)) 0x100810))(0x140006, STR_0023D778, object->pos.x, object->pos.y, object->pos.z);
            (*((void (**)(s32, const char *, ...)) 0x100810))(0x140007, STR_0023D798, (object->rot.x * 360.0) / 65536.0, (object->rot.y * 360.0) / 65536.0, (object->rot.z * 360.0) / 65536.0);
            (*((void (**)(s32, const char *, ...)) 0x100810))(0x140008, STR_0023D7B8, object->scale.x, object->scale.y, object->scale.z);
            (*((void (**)(s32, const char *, ...)) 0x100810))(0x140009, STR_0023D7D8, object->flags);
            (*((void (**)(s32, const char *, ...)) 0x100810))(0x14000A, STR_0023D7E8, object->unk32);
            (*((void (**)(s32, const char *, ...)) 0x100810))(0x14000B, STR_0023D7F8, object->unk54.x);
            (*((void (**)(s32, const char *, ...)) 0x100810))(0x14000C, STR_0023D808, object->unk54.y);
            (*((void (**)(s32, const char *, ...)) 0x100810))(0x14000D, STR_0023D818, object->unk54.z);
            (*((void (**)(s32, const char *, ...)) 0x100810))(0x14000E, STR_0023D828, object->unk60);
            (*((void (**)(s32, const char *, ...)) 0x100810))(0x14000F, STR_0023D838, object->unk36);
        }
        (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000B, STR_0023D848, D_00236ACC);
        if (part != ((void *) 0)) {
            Vec3 size;
            Angle3 offset;
            if (D_00236AD8 != 0) {
                part->flags &= 0xFFFFFFF7;
            } else {
                part->flags |= 8;
            }
            (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000C, STR_0023D748, D_00236AF8[D_00236AD8]);
            if (D_00236AC0 >= 3) {
                (*((void (**)(s32, const char *, ...)) 0x100810))(0x140005, STR_0023D768, part->unk2);
                (*((void (**)(s32, const char *, ...)) 0x100810))(0x140006, STR_0023D858, part->pos.x, part->pos.y, part->pos.z);
                (*((void (**)(s32, const char *, ...)) 0x100810))(0x140007, STR_0023D878, (part->rot.x * 360.0) / 65536.0, (part->rot.y * 360.0) / 65536.0, (part->rot.z * 360.0) / 65536.0);
                (*((void (**)(s32, const char *, ...)) 0x100810))(0x140008, STR_0023D898, part->scale.x, part->scale.y, part->scale.z);
                (*((void (**)(s32, const char *, ...)) 0x100810))(0x140009, STR_0023D8B8, part->flags);
                (*((void (**)(s32, const char *, ...)) 0x100810))(0x14000A, STR_0023D8C8, part->unk38);
                {
                    DebugMotion *motion = part->motion;
                    if (motion != ((void *) 0)) {
                        (*((void (**)(s32, const char *, ...)) 0x100810))(0x14000B, STR_0023D8D8, motion->unk8);
                        (*((void (**)(s32, const char *, ...)) 0x100810))(0x14000C, STR_0023D8E8, motion->unkC);
                        (*((void (**)(s32, const char *, ...)) 0x100810))(0x14000D, STR_0023D8F8, motion->unk10);
                        (*((void (**)(s32, const char *, ...)) 0x100810))(0x14000E, STR_0023D908, motion->unk14);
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
            (*((void (**)(void)) 0x10087C))();
            (*((void (**)(Vec3 *)) 0x100A7C))(&object->pos);
            (*((void (**)(Angle3 *, s32)) 0x100908))(&object->rot, 0);
            func_00232880(&object->unk54, &size, 0xFFC0C0C0);
            (*((void (**)(void)) 0x10080C))();
        }
    }
}
