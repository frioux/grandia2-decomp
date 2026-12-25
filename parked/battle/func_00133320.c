#include "common.h"

typedef struct {
    u8 pad0[0x58];
    s32 next;
    u8 pad5C[0x18];
    s32 unk74;
    u8 pad78[0x254 - 0x78];
} Unk161B18;

typedef struct {
    s32 unk0;
    s32 index;
    s32 unk8;
} Unk165DD0;

extern Unk161B18 D_00161B18[];
extern Unk165DD0 D_00165DD0;
extern s32 func_0010CD10(void);

void func_00133320(void) {
    s32 index = D_00165DD0.index;
    Unk161B18 *table = D_00161B18;
    s32 n = table[index].next;

    if (n >= 4 && D_00161B18[n].unk74 < 5) {
        D_00165DD0.unk8 = func_0010CD10();
    }
}
