#include "common.h"

typedef struct {
    u8 pad[0x10];
    u32 buttons;
} Pad;
typedef struct {
    s32 a;
    s32 b;
} Pair;
extern char D_003FA920[], D_003FA938[];
extern s32 D_002AF458;
extern Pair D_002AF450;
extern s32 printf(const char *, ...);
extern void func_002544B0(void *);
extern void func_002507F0(void);
extern void func_002530E0(s32, s32, s32, s32);
extern s32 func_002508A0(void);
extern void func_00250A58(void);
extern void func_0025C5B0(s32, s32, s32);
extern void func_00250C18(s32);
extern void func_00250C20(s32);
extern void func_00250C10(void);
extern void func_0025DBA0(void);
extern void func_002544E8(s32);
extern Pad *func_002510F8(s32);
extern void func_00252A10(void);

void func_00250920(void) {
    s32 r;
    Pad *pad;

    printf(D_003FA920);
    func_002544B0(func_002507F0);
    func_002530E0(0, 0, 0, 0);
    if (func_002508A0() != 8) {
        func_00250A58();
        func_0025C5B0(0, 0, 0);
        r = func_002508A0();
        func_00250C18(r);
        goto top;
    changed:
        func_00250C18(r);
        printf(D_003FA938, D_002AF450.a, D_002AF450.b);
        D_002AF458 = 0;
    frame:
        func_00250C20(r);
        if (pad->buttons & 4) {
            goto quit;
        }
        if (pad->buttons & 8) {
            goto quit;
        }
        {
            func_0025DBA0();
        top:
            func_002544E8(0);
            pad = func_002510F8(0);
            if (D_002AF458 == 0) {
                goto frame;
            }
            r = func_002508A0();
            if (r != 8) {
                goto changed;
            }
        }
    quit:
        func_00250C10();
    }
    func_002544B0(0);
    func_00252A10();
}
