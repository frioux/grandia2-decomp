#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108348[];
extern u8 D_00108380[];
extern u8 btlReadBufferPtr[];
extern s32 func_01044230(s32);
extern s32 func_01044328(s32);

void func_01043FF0(s32 a0) {
    s32 v4;
    s32 v8;
    v4 = M(s32, a0, 0x118);
    v8 = M(s32, a0, 0x120);
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x118) = func_0010F410(4);
            v4 = M(s32, a0, 0x118);
            PanelSetValue(12, 0, 3);
            *(s32 *)v4 = 1;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            func_01044230(a0);
            if (!(*(s32 *)v4)) {
                njSetTexture(*(s32 *)(*(s32 *)D_00108380));
                njReLoadTextureNum(((*(s32 *)a0) + 4), ((PackEntry(*(s32 *)(*(s32 *)btlReadBufferPtr), 0)) + 32), 0x40000000, 0);
                M(s32, a0, 0x50)++;
                M(s32, a0, 0x54) = 0;
                M(s32, a0, 0x4c) = 0;
            }
            break;
        }
        break;
    case 1:
        if (M(s32, a0, 0x4c) >= 4) {
            *(s32 *)(*(s32 *)D_00108348) = 0;
            M(s32, *(s32 *)D_00108348, 0x4) = 0;
            M(s32, *(s32 *)D_00108348, 0x8) = 0;
            func_0011A2C8(a0, 128);
            func_0011A400(*(s32 *)a0);
            func_01044328(a0);
        }
        break;
    }
}
