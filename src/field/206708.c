#include "common.h"
#include "slots.h"

extern s32 gMcOperation;

s32 McGetOperation(void) {
    return gMcOperation;
}

typedef struct  {
    u32 data[13];
} S247390;
extern S247390 D_247390;
extern s32 D_002395C8;
extern s32 D_002395D0[32];
extern s32 D_00239650[32];

S247390 *FieldPadRead(void) {
    s32 now;
    s32 i;
    s32 held;
    S247390 *src = (*((S247390 *(**)(void)) pdGetPeripheralSlot))();
    D_247390 = *src;
    now = D_002395C8;
    for (i = 0; i < 32; i++) {
        if ((D_247390.data[2] >> i) & 1) {
            D_002395D0[i]++;
            held = now - D_00239650[i];
            if (held < 0) {
                held = 0;
            }
            if (D_002395D0[i] >= held) {
                D_002395D0[i] = 0;
                D_00239650[i]++;
                D_247390.data[4] |= 1 << i;
            }
        } else {
            D_002395D0[i] = 0;
            D_00239650[i] = 0;
        }
    }
    return &D_247390;
}
