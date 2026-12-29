#include "common.h"
#include "slots.h"

typedef struct {
    s16 state;
    s16 error;
    u32 result;
    u8 unk8[8];
    s32 unk10;
    u8 unk14[0x38];
    s32 unk4C;
    s32 unk50;
    s32 unk54;
    s32 unk58;
} Card;

extern Card *gCardPorts;
extern void CardClearPort(s32 port);

s32 CardOperationCallback(s32 port, s32 op, s32 arg) {
    Card *card = &gCardPorts[port];

    switch (op) {
    case 0x12:
        card->unk4C = 1;
        card->unk54 = (arg << 9) + 0x20;
        card->unk58 = arg;
        break;
    case 1:
        if (arg == 0) {
            card->state = op;
            if ((*(s32 (**)(s32, void *))mcGetDiskInfoSlot)(port, card->unk14) == 0) {
                card->error = op;
            } else {
                card->error = 0;
            }
            card->result = 0;
        } else {
            card->error = 0;
            card->result = 0xFFFFFF03;
        }
        break;
    case 2:
        if (card->unk50 != 0) {
            card->unk50 = 0;
        }
        CardClearPort(port);
        card->unk4C = 0;
        break;
    default:
        card->result = arg;
        ((s32 (*)(s32, void *)) (*((s32 *) 0x10023C)))(port, card->unk14);
        break;
    }
    card->unk10 = 0;
    return 0;
}
