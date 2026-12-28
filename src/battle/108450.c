#include "common.h"

typedef struct {
    u8 pad0[0x1E0];
    s32 result;
} Unk00161804;

extern s32 D_00161800;
extern Unk00161804 *D_00161804;
extern s32 D_00161884;
extern char D_00166200[];
extern s32 D_16C300;
extern s32 D_16C304;
extern s32 D_0016C308;
extern s32 D_0016C30C;
extern void func_0015FE40(void);
extern void func_001085E0(void);
extern s32 func_00109038(void);
extern void func_00109770(void);

#define SWAP ((s32 (**)(s32))0x100420)

s32 func_00108450(s32 mode, Unk00161804 *arg) {
    s32 width;
    s32 height;
    func_0015FE40();
    ((void (*)(char *)) *(s32 *)0x103E40)(D_00166200);
    D_00161800 = mode;
    D_00161804 = arg;
    if (mode == 1) {
        arg->result = 0;
        ((void (*)(s32 *, s32 *)) *(s32 *)0x1017B8)(&D_16C300, &D_16C304);
        D_0016C308 = ((s32 (**)(s32)) 0x100420)[0](0);
        D_0016C30C = ((s32 (**)(s32)) 0x100420)[0](1);
    }
    func_001085E0();
    if (D_00161884 >= 0) {
        while (func_00109038() >= 0) {
            ((void (*)(void)) *(s32 *)0x103E04)();
            ((void (*)(void)) *(s32 *)0x100AB0)();
        }
    }
    func_00109770();
    if ((D_00161800 == 1) && (D_00161804->result < 2)) {
        ((void (*)(s32 *, s32 *)) *(s32 *)0x1017B8)(&width, &height);
        ((s32 (**)(s32)) 0x100420)[0](0);
        ((s32 (**)(s32)) 0x100420)[0](1);
        width += 0xFFDFFFE0;
        height += 0xFFDFFFE0;
    }
    return 3;
}
