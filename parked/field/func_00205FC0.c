/* score 10 - operand order of one addu in the id copy loop */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 state;
    s32 unk4;
    s32 unk8;
    u8 name[0x20];
    u8 unk2C;
    u8 ids[8];
    u8 unk35;
    u8 pad36[6];
} S23A390;
typedef struct  {
    u8 pad0[0x9A];
    u8 id;
    u8 pad9B[0x6C - 1];
} S205FC0Member;
extern S23A390 *D_0023A390;
extern u8 *D_0023A38C;
extern s32 D_002395B8;
extern s32 func_00205B70(u8 *);
extern void func_00205BD0(s32, s32);

void func_00205FC0(void *unused, s32 slot) {
    S23A390 *s = D_0023A390;
    S23A390 *new_var2;
    s32 i;
    int new_var;
    s += slot;
    switch (s->state) {
        new_var2 = s;
        case 0:
            if (func_00205B70(D_0023A38C) == 0) {
            for (i = 0; i < 0x20; i++) {
                s->name[i] = 0;
            }
            (*((void (**)(u8 *, u8 *, s32)) memcpySlot))(s->name, D_0023A38C + 0x14, 0x20);
            s->unk8 = *((s32 *) (D_0023A38C + 0x10));
            new_var = 0xD34;
            s->unk2C = D_0023A38C[new_var];
            s->unk35 = D_0023A38C[0xD3E];
            for (i = 0; i < 8; i++) {
                                s->ids[i] = D_0023A38C[0x9A + i * 0x6C];
            }
        } else {
            s->state = -0xBF;
        }
            break;
        case -0xFF:
            func_00205BD0(slot + 0x1000, 0);
            break;
        case -0xFD:
            func_00205BD0(slot + 0x2000, 0);
            break;
    }
    (*((void (**)(s32, s32, s32)) memsetSlot))(D_002395B8, 0, 0x2400);
}
