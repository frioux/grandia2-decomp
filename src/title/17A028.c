#include "common.h"
#include "slots.h"

extern s32 D_002395B4;

typedef struct  {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
} Stamp;
typedef struct  {
    u8 data[0x10];
} Block;

void func_0017A028(s32 a, s32 b, s32 c, s32 d) {
    Stamp stamp;
    Stamp copy;
    (*((void (**)(Stamp *)) func_0025F480Slot))(&stamp);
    copy.unk2 = stamp.unk2;
    copy.unk3 = stamp.unk3;
    copy.unk4 = stamp.unk4;
    copy.unk5 = stamp.unk5;
    copy.unk6 = stamp.unk6;
    copy.unk7 = stamp.unk7;
    copy.unk0 = stamp.unk0;
    func_00253540(a, b, c, d, &copy, 0x80000000);
}
