#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0xC];
} Entry;

typedef struct {
    void *entries;
    s32 count;
} Menu;

extern s32 gTextWork;
extern u8 *gTextTexInfo;
extern Menu D_002397C8;
extern Entry D_00239930[];
extern Entry D_00239948[];

void func_001A08A8(s32 a, s32 b, s32 c);
void func_001A2048(Menu *menu);

static inline s32 button_offset(s32 i) {
    return (i + 2) * 0x2C;
}

void func_001A2810(void) {
    s32 i;

    func_001A08A8(gTextWork, 0, 0x20000);
    for (i = 0; i < 2; i++) {
        njSetTextureInfo(gTextTexInfo + i * 0x2C, gTextWork, 0x8902, 0x200, 0x80);
        njSetTextureName(&D_00239930[i], gTextTexInfo + i * 0x2C, 0x88100000 + i, 0x40800000);
    }
    for (i = 0; i < 2; i++) {
        njSetTextureInfo(gTextTexInfo + button_offset(i), gTextWork, 0x8902, 0x20, 0x80);
        njSetTextureName(&D_00239948[i], gTextTexInfo + button_offset(i), 0x88100002 + i, 0x40800000);
    }
    do {
        D_002397C8.entries = D_00239930;
        D_002397C8.count = 4;
        do {
            func_001A2048(&D_002397C8);
        } while (0);
    } while (0);
}
