/* score 1015: the disc puts the shift of the second unsigned conversion elsewhere. */
#include "common.h"
#pragma cc 991111-01

extern u8 D_0040FF70[];
extern s32 D_002E6B00;
extern u32 D_002E70C0;
extern u32 D_002E70C4;
extern s32 D_002E7090;
extern s32 D_002E70D4;
extern s32 D_002E70DC;
extern s32 D_002E8480;
extern s32 mapModelCount;
extern char D_003FD560[];
extern char D_003FD590[];
extern char D_003FD5B0[];
extern char D_003FD5B8[];
extern char D_003FD5D8[];
extern s32 func_002903A8(void *, s32);
extern void printf(const char *, ...);
extern void func_00260408(void);
extern void func_002604D8(void);
extern void func_00260530(void *, s32);
extern void func_00260808(void);
extern s32 func_00270E90(void);
extern void func_0025AD40(s32, const char *, ...);
extern void func_0025DA68(void);

/* Send the debug text overlay, with the frame's timing figures. */
void func_0025F7E8(void) {
    s32 size = func_002903A8(D_0040FF70, 0);
    f32 cpu;
    f32 gpu;

    if (size > 0x1000) {
        printf(D_003FD560);
    }
    func_00260408();
    func_002604D8();
    func_00260530(D_0040FF70, size);
    func_00260808();
//{
    cpu = D_002E70C0 * 100.0f / 9765.625f;
    gpu = D_002E70C4 * 100.0f / 9765.625f;
//|
    cpu = (f32)D_002E70C0 * 100.0f / 9765.625f;
    gpu = (f32)D_002E70C4 * 100.0f / 9765.625f;
//|
    {
        f32 a = D_002E70C0;

        cpu = a * 100.0f / 9765.625f;
    }
    {
        f32 b = D_002E70C4;

        gpu = b * 100.0f / 9765.625f;
    }
//|
    {
        s32 a = D_002E70C0;
        u32 b;

        cpu = a * 100.0f / 9765.625f;
        gpu = b * 100.0f / 9765.625f;
        b = D_002E70C4;
    }
//|
    cpu = 100.0f * D_002E70C0 / 9765.625f;
    gpu = 100.0f * D_002E70C4 / 9765.625f;
//}
    if (D_002E7090 != 0) {
        func_0025AD40(0x240002, D_003FD590, D_002E70D4, D_002E6B00 / 1024, func_00270E90());
        func_0025AD40(0x480002, D_003FD5B0, D_002E8480);
        func_0025AD40(0x240003, D_003FD5B8, cpu, gpu, (0x80000 - D_002E70DC) / 256);
        func_0025AD40(0x470003, D_003FD5D8, mapModelCount);
    }
    func_0025DA68();
}
