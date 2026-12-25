/* Score 35, same size and control flow: the loop's count, save pointer and list address take a1/a2/a3 in another order. */
#include "common.h"

typedef struct  {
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
            entry++;
            continue;
        }
        do {
            if (D_0023A358[0x668] == entry->unk0) {
                D_002373FC[D_002373F8] = i;
                do {
                } while (0);
                (*(volatile s32 *)&D_002373F8)++;
            }
        } while (0);
        entry++;
        if (D_002373F8 >= 8) {
            break;
        }
    }
}
