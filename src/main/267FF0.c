#include "common.h"

typedef struct {
    s32 type;
    u8 pad[0x68];
} E;
extern E D_00B891F0[];
extern s32 D_00B891EC;
extern s32 D_00BB5758;
extern E *D_00BB47B8[];
extern s32 D_002E7150;
extern char D_003FDC70[];
extern char D_003FDC98[];
extern void func_002A6A80(char *, ...);
extern E *func_00267F40(void);

E *func_00267FF0(void) {
    E *e;

    if ((D_002E7150 & 0x300000) == 0x100000) {
        e = func_00267F40();
        e->type |= 0x80;
        return e;
    }
    if (D_00B891EC >= 0x640) {
        func_002A6A80(D_003FDC70, D_00B891EC);
        return D_00BB47B8[0];
    }
    if (D_00BB5758 >= 0x3E8) {
        func_002A6A80(D_003FDC98, D_00BB5758);
        return D_00BB47B8[0x3E7];
    }
    e = &D_00B891F0[D_00B891EC++];
    D_00BB47B8[D_00BB5758++] = e;
    e->type = 1;
    return e;
}
