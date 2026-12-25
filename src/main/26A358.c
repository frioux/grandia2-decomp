#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 flags;
    s32 unk10;
    s32 age;
} E;
extern E D_00BB5C18[500];
extern void func_0026A308(E *);

void func_0026A358(void) {
    E *e = D_00BB5C18;
    s32 i;

    for (i = 499; i >= 0; i--, e++) {
        if (e->flags & 1) {
            if (e->flags & 2) {
                if (e->flags & 0x20) {
                    func_0026A308(e);
                }
            } else {
                if (++e->age >= 3) {
                    func_0026A308(e);
                }
            }
            e->unk10 = 0;
            e->flags &= ~6;
        }
    }
}
