#include "common.h"
#include "field_debug.h"

extern s32 D_00236BC8;
extern void func_0018B8E8(s32 *, s32, f32);
extern void func_0018BB60(void *, s32, f32);
extern s32 MapWallListGetCount(void);
extern s32 MapWallGet(s32);

void func_0018BCE8(void) {
    s32 *temp_v0_2;
    s32 temp_v0;
    s32 temp_v1;
    s32 var_s0;
    if (D_00236BC8 != 0) {
        var_s0 = 0;
        temp_v0 = MapWallListGetCount();
        if (temp_v0 > 0) {
            do {
                temp_v0_2 = MapWallGet(var_s0);
                temp_v1 = *temp_v0_2;
                if (temp_v1 == 1) {
                    func_0018B8E8((s32 *) (((u8 *) temp_v0_2) + 4), 0x88404040, 200.0f);
                } else
                    if (temp_v1 == 2) {
                    func_0018BB60((s32 *) (((u8 *) temp_v0_2) + 4), 0x88404040, 200.0f);
                }
                var_s0 += 1;
            }
            while (var_s0 < temp_v0);
        }
    }
}

typedef struct {
    u8 pad0[4];
    s32 flags;
    f32 rotation[3];
    u8 pad14[0xC];
    f32 scale[3];
    u8 pad2C[6];
    u16 unk32;
    u8 pad34[4];
    s16 unk38;
    u8 pad3A[6];
    f32 unk40;
} Model;

typedef struct {
    u8 pad0[8];
    s16 unk8;
} Motion;

typedef struct {
    u8 pad0[2];
    s16 id;
    u16 unk4;
    u16 unk6;
    u16 flags;
    u16 unkA;
    Model *model;
    u8 pad10[4];
    f32 unk14;
    f32 position[3];
    s32 angle;
    u8 pad28[0x1C];
    s8 unk44;
    s8 unk45;
    u8 pad46[4];
    s16 unk4A;
    u8 *parts; /* 0x2C: the model pointers, then every 0x10 */
} Character;

extern s32 D_00236BE0; /* row */
extern f32 D_00236BE4[]; /* scale */
extern s32 D_00236BE8; /* cursor line */
extern s32 D_00236BEC; /* character shown */
extern s32 func_001D3DF8(void);
extern Character *func_001D5200(s32);

/* "CHARACTER": shows one character and scales all of them */
void DebugCharacterPage(void) {
    s32 count;
    s32 changed = 0;
    s32 pressed;
    Character *character;
    Model *model;
    Motion *motion;
    s32 i;
    s32 k;

    count = func_001D3DF8();
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00236BE0 -= 1;
        }
        if ((pressed = gFieldPad->pressed) & 0x20) {
            D_00236BE0 += 1;
        }
        if (D_00236BE0 >= 2) {
            D_00236BE0 = 0;
        }
        if (D_00236BE0 < 0) {
            D_00236BE0 = 1;
        }
        switch (D_00236BE0) {
        case 0:
            D_00236BE8 = 0;
            if (pressed & 0x40) {
                D_00236BEC -= 1;
            }
            if (pressed & 0x80) {
                D_00236BEC += 1;
            }
            if (D_00236BEC >= count) {
                D_00236BEC = count - 1;
            }
            if (D_00236BEC < 0) {
                D_00236BEC = 0;
            }
            break;
        case 1:
            D_00236BE8 = 0x11;
            if (pressed & 0x40) {
                changed = 1;
                D_00236BE4[0] -= 0.1f;
            }
            if (pressed & 0x80) {
                changed = 1;
                D_00236BE4[0] += 0.1f;
            }
            break;
        }
    }
    if (changed) {
        for (i = 0; (character = func_001D5200(i)) != NULL; i++) {
            if (character->flags & 0x10) {
                Model *body = character->model;

                body->scale[0] = D_00236BE4[0];
                body->flags &= ~4;
                body->scale[1] = D_00236BE4[0];
                body->scale[2] = D_00236BE4[0];
                if (character->parts != NULL) {
                    for (k = 0; k < 3; k++) {
                        model = *(Model **)(character->parts + 0x2C + k * 0x10);
                        if (model != NULL) {
                            model->scale[0] = D_00236BE4[0];
                            model->flags &= ~4;
                            model->scale[1] = D_00236BE4[0];
                            model->scale[2] = D_00236BE4[0];
                        }
                    }
                }
            }
        }
    }
    character = func_001D5200(D_00236BEC);
    motion = (Motion *)character->parts;
    DebugPrintf(0xA0002, STR_0023EF18);
    DebugPuts((D_00236BE8 + 5) | 0x10000, STR_0023EF28);
    DebugPrintf(0xA0003, STR_0023EF30, count);
    DebugPrintf(0x20005, STR_0023EF40, D_00236BEC);
    if (character != NULL) {
        DebugPrintf(0x20006, STR_0023EF50, character->id);
        DebugPrintf(0x20007, STR_0023EF60, character->unk4);
        DebugPrintf(0xC0007, STR_0023EF70, character->unk6);
        DebugPrintf(0x20008, STR_0023EF80, character->flags);
        DebugPrintf(0xF0008, STR_0023EF90, character->unkA);
        DebugPrintf(0x20009, STR_0023EFA0, character->unk4A);
        DebugPrintf(0x2000A, STR_0023EFB0, character->unk14);
        model = character->model;
        DebugPrintf(0x2000B, STR_0023EFC0, model->rotation[0], model->rotation[1], model->rotation[2]);
        DebugPrintf(0x2000C, STR_0023EFE0, character->position[0], character->position[1], character->position[2]);
        DebugPrintf(0x2000D, STR_0023F000, (f32)(character->angle * 360.0 / 65536.0));
        DebugPrintf(0x2000E, STR_0023F010, character->unk44);
        DebugPrintf(0x2000F, STR_0023F020, character->unk45);
        DebugPrintf(0x20011, STR_0023F030);
        DebugPrintf(0x20012, STR_0023F040, model->unk38);
        DebugPrintf(0x20013, STR_0023F050, model->unk40);
        DebugPrintf(0x20014, STR_0023F060, model->unk32);
        if (motion != NULL) {
            DebugPrintf(0x20015, STR_0023F070, motion->unk8);
        }
        DebugPrintf(0x20016, STR_0023F080, D_00236BE4[0]);
        if (character->parts != NULL) {
            for (i = 0; i < 4; i++) {
                DebugPrintf((i + 0x17) | 0x20000, STR_0023F090, i, *(u8 *)((s32)character->parts + (i << 4) + 0x19));
            }
        }
    }
}
