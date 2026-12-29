#include "common.h"
#include "field_stream.h"

FieldStream *func_00204360(s32 slot) {
    return &D_002395B4[slot];
}

s32 func_00204378(s32 arg0, s32 arg1, s32 arg2) {
    s32 size = (*(s32 (**)(void))0x100244)();
    s32 result = -1;

    if (size > 0) {
        result = (*(s32 (**)(s32, s32, s32, s32))0x100260)(arg0, arg1, arg2, size);
    }
    return result;
}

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

void func_002043E0(s32 a, s32 b, s32 c, s32 d) {
    Stamp stamp;
    Stamp copy;
    (*((void (**)(Stamp *)) 0x1017D4))(&stamp);
    copy.unk2 = stamp.unk2;
    copy.unk3 = stamp.unk3;
    copy.unk4 = stamp.unk4;
    copy.unk5 = stamp.unk5;
    copy.unk6 = stamp.unk6;
    copy.unk7 = stamp.unk7;
    copy.unk0 = stamp.unk0;
    (*((s32 (**)(s32, s32, s32, s32, Stamp *, u32)) 0x100284))(a, b, c, d, &copy, 0x80000000);
}
