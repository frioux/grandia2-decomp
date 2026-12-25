#include "common.h"

typedef struct {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
    s32 init_priority;
    s32 attr;
    s32 option;
    s32 pad[2];
} ThreadParam;
extern volatile s32 D_0040FF60, D_0040FF64, D_0040FF68;
extern s32 D_00420170;
extern s32 D_002E70D4;
extern volatile s32 D_002E70C8;
extern u8 D_004202C0[];
extern u8 D_004096F0[];
extern void func_0025FF98(void), func_0025FA38(void);
extern s32 func_002608F8(void);
extern s32 CreateThread(ThreadParam *);
extern void StartThread(s32, s32);
extern void func_00260A40(void);
extern s32 printf(const char *, ...);
extern char D_003FD5F8[];
extern void D_0025FB68(void);
extern void func_002A4740(s32, void (*)(void), s32);
extern void func_002A5550(s32);

void func_00260238(void) {
    ThreadParam p;
    s32 id;

    D_0040FF60 = 0;
    D_0040FF64 = 0;
    D_0040FF68 = 0;
    D_002E70D4 = 0;
    D_002E70C8 = 0;
    func_0025FF98();
    p.entry = func_0025FA38;
    p.stack = D_004202C0;
    p.stackSize = 0x800;
    p.priority = 1;
    p.gp = D_004096F0;
    p.option = 0;
    id = CreateThread(&p);
    D_00420170 = id;
    StartThread(id, 0);
    if (func_002608F8() == -1) {
        printf(D_003FD5F8);
        for (;;) {
        }
    }
    func_00260A40();
    func_002A4740(2, D_0025FB68, 0);
    func_002A5550(2);
}
