#include "common.h"
/* score 110: the fade counter is decremented one instruction later, and one register pair is stored in the other order. */

typedef struct  {
    u64 data;
    u64 reg;
} Tag;
extern volatile s32 D_002E70C8;
extern Tag D_00420180[];

u64 func_0025FF88();
void func_002604D8(void);
void func_00260530(void *, s32);
void func_00260808(void);

void func_0025FCF8(void) {
    Tag *p;
    s32 count;
    if (D_002E70C8 == 0) {
        return;
    }
    p = D_00420180;
    p->data = 0x1000000000000008;
    p->reg = 0xE;
    p++;
    D_002E70C8--;
    p->reg = 0x3F;
    p->data = 0;
    p++;
    p->data = func_0025FF88() | (((u64) 0x9D00) << 17);
    p->reg = 0x4E;
    p++;
    p->data = 0x30000;
    p->reg = 0x47;
    p++;
    p->data = 1;
    p->reg = 0x1A;
    p++;
    p->data = 0x14;
    p->reg = 0x3B;
    p++;
    p->data = 0x44;
    p->reg = 0x42;
    p++;
    p->data = 0x60;
    p->reg = 0x14;
    p++;
    p->data = 0xEA8028000;
    p->reg = 6;
    p++;
    p->data = 0x50AB400000000001;
    p->reg = 0x41343;
    p++;
    ((s32 *) p)[0] = D_002E70C8 << 4;
    ((s32 *) p)[1] = 0;
    ((s32 *) p)[2] = 0;
    ((s32 *) p)[3] = 0;
    p++;
    ((s32 *) p)[0] = 0x6B60;
    ((s32 *) p)[1] = 0x7170;
    ((s32 *) p)[2] = 0;
    ((s32 *) p)[3] = 0;
    p++;
    ((s32 *) p)[0] = (D_002E70C8 + 0x264) << 4;
    ((s32 *) p)[1] = (D_002E70C8 + 0x1A4) << 4;
    ((s32 *) p)[2] = 0;
    ((s32 *) p)[3] = 0;
    p++;
    ((s32 *) p)[0] = 0xFF;
    ((s32 *) p)[1] = 0xFF;
    ((s32 *) p)[2] = 0xFF;
    ((s32 *) p)[3] = 0x80;
    p++;
    ((s32 *) p)[0] = 0x94A0;
    ((s32 *) p)[1] = 0x8EA0;
    ((s32 *) p)[2] = 0;
    ((s32 *) p)[3] = 0;
    p++;
    p->reg = 0xE;
    p->data = 0x1000000000008001;
    p++;
    p->reg = 0x3F;
    p->data = 0;
    func_002604D8();
    p++;
    count = (((s32) p) - ((s32) D_00420180)) >> 4;
    func_00260530(D_00420180, count);
    func_00260808();
}
