#include "common.h"

typedef struct {
    s32 type;
    u8 pad[0x68];
} E;
extern E D_00B891F0[];
extern s32 D_00B891EC;
extern E *D_00BB5760[];
extern s32 D_00BB5C10;
extern char D_003FDC10[];
extern char D_003FDC40[];
extern void func_002A6A80(char *, ...);

E *func_00267F40(void) {
    E *e;

    if (D_00B891EC >= 0x640) {
        func_002A6A80(D_003FDC10, D_00B891EC);
        return D_00BB5760[0];
    }
    if (D_00BB5C10 >= 0x12C) {
        func_002A6A80(D_003FDC40, D_00BB5C10);
        return D_00BB5760[0x12C - 1];
    }
    e = &D_00B891F0[D_00B891EC++];
    D_00BB5760[D_00BB5C10++] = e;
    e->type = 1;
    return e;
}
