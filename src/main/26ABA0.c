#include "common.h"

extern s32 __th_get_polyvtx_buff_pt(s32);
extern void memcpy(s32, s32, s32);
extern s32 D_00844E88;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad[0x18];
} Obj;
extern Obj D_840388[];

void func_0026ABA0(Obj *o, s32 arg1, s32 count, s32 data) {
    s32 size;
    s32 buffer;

    if (arg1 != 0) {
        s32 size24 = count * 0x18;
        s32 buffer24 = __th_get_polyvtx_buff_pt(size24);

        o->unk4 = buffer24;
        memcpy(buffer24, data, size24);
    } else {
        s32 size16 = count * 0x10;
        s32 buffer16 = __th_get_polyvtx_buff_pt(size16);

        D_840388[D_00844E88].unk4 = buffer16;
        memcpy(buffer16, data, size16);
    }
}
