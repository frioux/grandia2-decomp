#include "common.h"

typedef struct {
    u32 kind;
} Head;
typedef struct {
    s32 unk0;
    u32 *info;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    u32 head;
    u16 unk1C;
    u16 format;
} Tex;
extern s32 func_00273DF0(s32);
extern u32 func_00272630(u32 *);
extern u32 func_00273CF8(u32 *);
extern u32 func_00273D48(u32 *);
extern s32 func_00270A58(s32, s32, u32);

void func_002738E0(u32 *tex) {
    u32 *info = tex + 6;
    s32 psm = func_00273DF0(info[1]);

    if (((u16 *)tex)[13] == 0x500 || ((u16 *)tex)[13] == 0x600) {
        psm = 0x14;
    } else if (((u16 *)tex)[13] == 0x700 || ((u16 *)tex)[13] == 0x800) {
        psm = 0x13;
    }
    if (tex[0] == 0x88000001 || (func_00272630(tex) >= 0x100 && (tex[0] & 0xFF000000) != 0x89000000 && (tex[0] & 0xFF000000) != 0x88000000)) {
        u32 w = func_00273CF8(info);
        u32 h = func_00273D48(info);

        info[7] = func_00270A58(w, h, psm);
    } else {
        info[7] = 0xFFFFFFFD;
    }
    if ((s32)info[7] == -3)
    {
        info[7] = 0;
    }
}
