#include "common.h"

typedef struct {
    u8 pad0[2];
    s16 count;
} Party;

typedef struct {
    u8 pad0[0x524];
    u8 members;
} Save;

extern Party D_00239840;
extern Save *D_0023A358;
extern s32 D_0023A8E0;
extern s32 D_0023A8E4;
extern void func_0020CCB0(s32);
extern void func_0020CF50(s32);

/* loads the party's models one a call; 1 when done */
s32 func_0020C518(void) {
    if (D_0023A8E0 == 0) {
        D_00239840.count = (D_0023A8E4 = 0);
        D_0023A8E0 = 1;
    }
    if ((D_0023A358->members >> (7 - D_0023A8E4)) & 1) {
        s32 id = D_0023A8E4 + 1;

        func_0020CCB0(id);
        func_0020CF50(id);
    }
    D_0023A8E4++;
    if (D_00239840.count >= 4 || D_0023A8E4 == 8) {
        do {
            D_0023A8E0 = 0;
        } while (0);
        return 1;
    }
    return 0;
}
