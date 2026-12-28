/* Score 5: the mismatch branch of the second test lands one instruction early (the disc skips the reload of the count). */
#include "common.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 unk4[0x14];
} Unk1B73A8;

extern Unk1B73A8 *D_0023A394;
extern s32 D_0023A39C;
extern u8 *D_0023A358;
extern s32 D_002373F8;
extern u8 D_002373FC[8];
extern void func_00192308(u16 flag, s32 value);

void func_001B73A8(void) {
    Unk1B73A8 *entry = D_0023A394;
    s32 i;

    func_00192308(0x8F7, 0);
    D_0023A358[0x669] = 0;
    D_002373F8 = 0;
    for (i = 0; i < 8; i++) {
        func_00192308(0x860 + i, 0);
        D_002373FC[i] = 0;
    }
    for (i = 0; i < D_0023A39C; i++) {
        if (entry->unk2 == 0) {
            do {
            } while (0);
            entry++;
            continue;
        }
        if (D_0023A358[0x668] == entry->unk0) {
            D_002373FC[D_002373F8] = i;
            do {
            } while (0);
            (*(volatile s32 *)&D_002373F8)++;
        }
        entry++;
        if (*(volatile s32 *)&D_002373F8 >= 8) {
            break;
        }
    }
}
