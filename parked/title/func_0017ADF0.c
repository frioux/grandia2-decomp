// Parked: score 750. The second parameter is moved to another register at entry.
#include "common.h"

extern s32 D_00187C28;
extern s32 D_0018BA80;

void func_0017AD90(void) {
    s32 new_var;
    new_var = D_0018BA80;
    if (D_00187C28 != 0) {
        (*((s32 (**)(s32, s32, s32)) 0x10199C))(new_var, 0, 0x564);
        return;
    }
    (*((s32 (**)()) 0x10199C))(new_var, 0, 0x258);
}
typedef struct  {
    u8 unk0[0x10];
    s32 time;
    char name[0x20];
    u8 unk34[0xD34 - 0x34];
    u8 unkD34;
    u8 unkD35[9];
    u8 unkD3E;
} Save17ADF0;
typedef struct  {
    s32 state;
    s32 unk4;
    s32 time;
    char name[0x20];
    u8 unk2C;
    u8 levels[8];
    u8 unk35;
    u8 unk36[6];
} Slot17ADF0;
extern s32 func_0017AA78();
extern void func_0017AAD8();
extern s32 D_00187B2C;
extern Save17ADF0 *D_0018BA84;

void func_0017ADF0(s32 unused, s32 slot) {
    Slot17ADF0 *s = (Slot17ADF0 *) (D_0018BA80 + (slot * 0x3C));
    s32 i;
    switch (s->state) {
        case 0:
            if (func_0017AA78(D_0018BA84, 0) == 0) {
            {
                char *p = &s->name[0x1F];
                for (i = 0x1F; i >= 0; i--) {
                    *(p--) = 0;
                }
            }
            (*((void (**)(char *, char *, s32)) 0x1019A0))(s->name, D_0018BA84->name, 0x20);
            s->time = D_0018BA84->time;
            s->unk2C = D_0018BA84->unkD34;
            s->unk35 = D_0018BA84->unkD3E;
            for (i = 0; i < 8; i++) {
                s->levels[i] = ((u8 *) D_0018BA84)[(i * 0x6C) + 0x9A];
            }
        } else {
            s->state = -0xBF;
        }
            break;
        case -255:
            func_0017AAD8(slot + 0x1000, 0, i);
            break;
        case -253:
            func_0017AAD8(slot + 0x2000, 0);
            break;
    }
    (*((void (**)(s32, s32, s32)) 0x10199C))(D_00187B2C, 0, 0x2400);
}
