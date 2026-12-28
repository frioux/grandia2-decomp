#include "common.h"

typedef struct  {
    u8 pad0[8];
    u32 held;
    u32 unkC;
    u32 pressed;
} DebugPad;
extern DebugPad *gFieldPad;
extern s32 gDebugPage;

inline static u64 DebugFlagBit(u64 v, s32 n) {
    return (v >> n) & 1;
}
typedef struct  {
    s32 code;
    char *name;
} CodeName;
extern s32 D_002458D8[];
extern s32 D_002458F0[];
extern s32 D_0024591C;
extern s32 D_00245920;
extern s32 D_00245924;
extern s32 D_00245928;
extern s32 D_0024592C;
extern s32 D_00245930;
extern CodeName D_00236598[];
extern CodeName D_002365E8[];
extern CodeName D_00236608[];
extern s32 D_00239814;
extern char *func_00179D28(s32, CodeName *, s32);

void DebugDiscStatusPage(void) {
    s32 status;
    s32 file;
    char *name;
    (*((void (**)(s32, const char *, ...)) 0x100810))(0xA0002, STR_0023CA08);
    status = (*((s32 (**)(void)) 0x100344))();
    if (D_002458D8[0] != status) {
        for (D_00245930 = 3; D_00245930 >= 0; D_00245930--) {
            D_002458D8[D_00245930 + 1] = D_002458D8[D_00245930];
        }
        D_002458D8[0] = status;
    }
    (*((void (**)(s32, const char *)) 0x100818))(0x20005, STR_0023CA18);
    for (D_00245930 = 0; D_00245930 < 5; D_00245930++) {
        name = func_00179D28(D_002458D8[D_00245930], D_00236598, 10);
        if (name != 0) {
            (*((void (**)(s32, const char *)) 0x100818))((((D_00245930 * 8) + 5) << 16) | 6, name);
        }
    }
    D_0024591C = (*((s32 (**)(s32)) 0x10035C))((*((s32 (**)(void)) 0x100360))());
    if (D_002458F0[0] != D_0024591C) {
        for (D_00245930 = 3; D_00245930 >= 0; D_00245930--) {
            D_002458F0[D_00245930 + 1] = D_002458F0[D_00245930];
        }
        D_002458F0[0] = D_0024591C;
    }
    (*((void (**)(s32, const char *)) 0x100818))(0x20007, STR_0023CA28);
    for (D_00245930 = 0; D_00245930 < 5; D_00245930++) {
        name = func_00179D28(D_002458F0[D_00245930], D_002365E8, 4);
        if (name != 0) {
            (*((void (**)()) 0x100818))((((D_00245930 * 10) + 5) << 16) | 8, 0);
        }
    }
    file = (*((s32 (**)(void)) 0x10036C))();
    (*((void (**)(s32, const char *)) 0x100818))(0x20009, STR_0023CA38);
    if (file != 0) {
        D_00245920 = (*((s32 (**)(s32)) 0x10035C))(file);
        name = func_00179D28(D_00245920, D_002365E8, 4);
        if (name != 0) {
            (*((void (**)(s32, const char *)) 0x100818))(0x140009, name);
        } else {
            (*((void (**)(s32, s32, s32)) 0x100820))(0x140009, D_00245920, 4);
        }
        D_00245924 = (*((s32 (**)(s32)) 0x100368))(file);
        D_00245928 = (*((s32 (**)(s32)) 0x100358))(file);
        (*((void (**)(s32, s32 *)) 0x100354))(file, &D_0024592C);
        D_00245928 = (*((s32 (**)(s32)) 0x100358))(file);
    } else {
        (*((void (**)(s32, const char *)) 0x100818))(0x140009, STR_0023CA50);
    }
    (*((void (**)(s32, const char *)) 0x100818))(0x2000A, STR_0023CA58);
    name = func_00179D28(D_00245924, D_00236608, 4);
    if (name != 0) {
        (*((void (**)(s32, const char *)) 0x100818))(0x1B000A, name);
    } else {
        (*((void (**)(s32, s32, s32)) 0x100820))(0x1B000A, D_00245924, 4);
    }
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000B, STR_0023CA70, D_00245928);
    (*((void (**)(s32, const char *, ...)) 0x100810))(0x2000C, STR_0023CA80, D_0024592C);
    if ((D_00239814 % 150) == 0) {
        (*((void (**)(s32)) 0x100394))(D_00239814);
    }
}
