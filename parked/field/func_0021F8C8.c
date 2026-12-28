/* score 10 - near miss, registers or instruction order differ */
#include "common.h"

typedef struct  {
    u8 unk0[2];
    s16 id;
    u8 unk4;
    u8 flags;
    u8 pad6[0x16];
    s32 handles[4];
} S21F8C8;
extern s32 *D_0024950C;
extern S21F8C8 *func_0021F700(s32);

void func_0021F8C8(s32 id) {
    s32 n = *D_0024950C;
    s32 i = 0;
    s32 *new_var;
    s32 mask = -2;
    S21F8C8 *e;
    s32 *p;
    s32 j;
    while (i < n) {
        e = func_0021F700(i++);
        if ((e->flags & 1) && (e->id == id)) {
            p = e->handles;
            for (j = 3; j >= 0; j--) {
                if ((*p) != 0) {
                    (*((void (**)(void)) 0x1008BC))();
                }
                p++;
            }
            new_var = &mask;
            e->flags &= *new_var;
            break;
        }
    }
}
