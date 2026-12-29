#include "common.h"

extern u8 *gSaveData;
extern u8 gEvtScnrCondition; /* the script's condition */

u8 *EvtScnrReadU16(u8 *p, u16 *value);
void EvtScnrFlagSet(s32 flag, s32 value); /* writes a game flag */
s32 EvtScnrFlagGet(s32 flag);             /* reads one */

s32 SaveFlagTest(u16 flag) {
    return (*(gSaveData + (flag >> 3) + 0x574) >> (~flag & 7)) & 1;
}

/* Script code 0x0B: clears, sets or tests a game flag. */
u8 *EvtScnrOpFlag(u8 *p) {
    u16 operand;
    s32 flag;
    u32 op;

    p = EvtScnrReadU16(p, &operand);
    op = operand;
    flag = op & 0x1FFF;
    op >>= 13;
    switch (op) {
    case 0:
        EvtScnrFlagSet(flag, 0);
        break;
    case 1:
        EvtScnrFlagSet(flag, 1);
        break;
    case 2: /* condition and not flag */
        if (gEvtScnrCondition == 1) {
            if (EvtScnrFlagGet(flag)) {
                gEvtScnrCondition = 0;
            } else {
                gEvtScnrCondition = 1;
            }
        }
        break;
    case 3: /* condition and flag */
        if (gEvtScnrCondition == 1) {
            if (EvtScnrFlagGet(flag)) {
                gEvtScnrCondition = 1;
            } else {
                gEvtScnrCondition = 0;
            }
        }
        break;
    case 4:
        EvtScnrFlagGet(flag);
        break;
    }
    return p;
}
