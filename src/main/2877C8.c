#include "common.h"

u32 func_0028E9E8(s32, s32);
s32 func_0028EA38(s32);
s32 func_0028E930(u64 *, s32);
s32 func_00287918(s32, void *);
typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
} Hdr;
s32 func_002877C8(s32 arg0, Hdr *arg1) {
    u32 a;
    u32 b;
    u32 c;
    u32 n;
    u32 i;

    func_0028E9E8(arg0, 0x22);
    a = func_0028E9E8(arg0, 3);
    func_0028EA38(arg0);
    b = func_0028E9E8(arg0, 0xF);
    func_0028EA38(arg0);
    c = func_0028E9E8(arg0, 0xF);
    func_0028EA38(arg0);
    arg1->unk0 = func_0028E9E8(arg0, 9);
    func_0028E9E8(arg0, 0x1E);
    n = func_0028E9E8(arg0, 3);
    arg1->unk8 = (a >> 2) & 1;
    arg1->unk4 = (a << 30) | (b << 15) | c;
    for (i = 0; i < n; i++) {
        func_0028E9E8(arg0, 8);
    }
    if (func_0028E930(arg0, 0x20) == 0x1BB) {
        arg1->unkC = 1;
        func_00287918(arg0, arg1);
    } else {
        arg1->unkC = 0;
    }
    return 1;
}
