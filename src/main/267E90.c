#include "common.h"

typedef struct {
    s32 type;
    u8 pad[0x68];
} E;
extern E D_00B891F0[];
extern s32 D_00B891EC;
extern E *D_00BB34F0[];
extern s32 D_00BB47B0;
extern char D_003FDBB0[];
extern char D_003FDBE0[];
extern void func_002A6A80(char *, ...);

E *func_00267E90(void) {
    E *e;

    if (D_00B891EC >= 0x640) {
        func_002A6A80(D_003FDBB0, D_00B891EC);
        return D_00BB34F0[0];
    }
    if (D_00BB47B0 >= 0x4B0) {
        func_002A6A80(D_003FDBE0, D_00BB47B0);
        return D_00BB34F0[0x4B0 - 1];
    }
    e = &D_00B891F0[D_00B891EC++];
    D_00BB34F0[D_00BB47B0++] = e;
    e->type = 1;
    return e;
}
