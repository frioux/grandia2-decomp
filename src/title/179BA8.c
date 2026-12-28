#include "common.h"
#include "slots.h"
s32 func_00179BA8(void) {
    return 0;
}

typedef struct {
    u8 *a;
    u8 *b;
} Pair;
extern u8 *D_00187CA0;
extern Pair D_00187CA8;
extern s32 D_00187CB0;
extern s32 D_00187CB4;
extern char D_0018CB88[];
extern char D_0018CB90[];
extern char D_0018CBA8[];
extern void *func_00185278(s32 size);
extern s32 func_00185190(char *name);
#define Open (*(s32 (**)(u8 *, s32))func_00254E40Slot)
#define Print (*(void (**)(char *, s32))func_00255240Slot)

void func_00179BB0(void) {
    D_00187CA0 = func_00185278(0x590);
    (*(void (**)(void *, s32, s32))memsetSlot)(D_00187CA0, 0, 0x590);
    D_00187CA8.a = D_00187CA0;
    D_00187CA8.b = D_00187CA0 + 0x2D0;
    D_00187CB0 = Open(D_00187CA8.a, 0x10);
    D_00187CB4 = Open(D_00187CA8.b, 0x10);
    func_00185190(D_0018CB88);
    Print(D_0018CBA8, D_00187CB0);
    (*(s32 (**)(char *, s32))func_00255240Slot)(D_0018CB90, D_00187CB4);
}
