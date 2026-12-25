#include "common.h"

extern void func_0018E3D0(s32 *);

void func_0018E340(s32 arg0, s32 arg1, s32 arg2) {
    u8 sp[16];
    func_0018E3D0(sp);
    (*((s32 (**)(s32, s32 *)) 0x1019A8))(arg0, sp);
    if (arg2 & 2) {
        if (arg2) {
            (*((s32 (**)()) 0x1019A8))(arg0, STR_0023F4A8);
            return;
        } else {
            (*((s32 (**)()) 0x1019A8))(arg0, STR_0023F4A8);
            return;
        }
    }
    if (arg2 & 4) {
        (*((s32 (**)()) 0x1019A8))(arg0, STR_0023F4B0);
    }
}

extern char D_0023F4B8[];
extern char D_0023F4C0[];
extern char D_0023F4C8[];
extern char D_0023F4D0[];
extern char D_0023F4D8[];
extern char D_0023F4E0[];
extern char D_0023F4E8[];
extern char D_0023F4F0[];
extern char D_0023F4F8[];

/* a command argument as text: the symbolic values by name, numbers as integer
 * or float */
void func_0018E3D0(char *buffer, s32 value, s32 kind) {
    char unused[0x40];
    union {
        s32 i;
        f32 f;
    } u;

    u.i = value;
    switch (u.i) {
    case 0x7FFFFFFF:
        (*(void (**)(char *, char *))0x101998)(buffer, D_0023F4B8);
        break;
    case 0x7FFFFFFE:
        (*(void (**)(char *, char *))0x101998)(buffer, D_0023F4C0);
        break;
    case 0x7FFFFFFD:
        (*(void (**)(char *, char *))0x101998)(buffer, D_0023F4C8);
        break;
    case 0x7FFFFFFC:
        (*(void (**)(char *, char *))0x101998)(buffer, D_0023F4D0);
        break;
    case 0x7FFFFFFB:
        (*(void (**)(char *, char *))0x1019AC)(buffer, D_0023F4D8);
        break;
    case 0x7FFFFFFA:
        (*(void (**)(char *, char *))0x101998)(buffer, D_0023F4E0);
        break;
    case 0x7FFFFFF0:
        (*(void (**)(char *, char *))0x101998)(buffer, D_0023F4E8);
        break;
    default:
        if (kind & 1) {
            (*(void (**)(char *, char *, ...))0x101998)(buffer, D_0023F4F0, u.i);
        } else {
            (*(void (**)(char *, char *, ...))0x101998)(buffer, D_0023F4F8, &u);
        }
        break;
    }
}
