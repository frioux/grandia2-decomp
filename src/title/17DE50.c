#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[2];
    u16 unk2;
    u8 unk4[0x36];
    u16 unk3A;
    u8 unk3C[0x10];
    s32 state;
    u8 unk50[4];
    s32 unk54;
    u32 file;
} Card17DE50;

extern Card17DE50 *CardGetPort(s32);
extern s32 CardStartMount();
extern s32 CardClosePort();
extern s32 CardUpdate();
extern s32 CardFileName();
extern s32 CardGetState();
extern s32 gTitleDebugMenu;

void CardCheckPorts(s32 slot, s32 *flags) {
    u8 stat[0x20];
    u8 name[0x10];
    s32 count;
    s32 i;
    s32 end;
    Card17DE50 *card;
    s32 n;

    count = 10;
    if (gTitleDebugMenu != 0) {
        count = 0x17;
    }
    if (slot != 0xFF) {
        i = slot;
        end = i + 1;
    } else {
        i = 0;
        end = 2;
    }
    mcInit(0, 0, 0, 0);
    for (; i < end; i++) {
        card = CardGetPort(i);
        *flags &= ~(0x10101 << i);
        if (card->state == 1) {
            if (card->file <= 0xFFFEFFFFU) {
                *flags |= 1 << i;
                CardStartMount(i);
                do {
                    CardUpdate(i, 0);
                } while (CardGetState() != 6);
                card = CardGetPort(i);
                if (card->unk3A >= 0x82 || card->unk2 == 0) {
                    *flags |= 1 << (i + 8);
                }
                for (n = 0; n < count; n++) {
                    CardFileName(n & 0xFF, name);
                    if (mcGetFileInfo(i, name, stat) == 0) {
                        *flags |= 1 << (i + 0x10);
                        n = count;
                    }
                }
                CardClosePort(i);
                do {
                    CardUpdate(i, 0);
                } while (CardGetState() != 6);
            } else {
                goto clear;
            }
        }
        if (card->file > 0xFFFEFFFFU) {
        clear:
            card->state = 0;
            card->unk54 = 0;
            card->file = 0;
        }
    }
}
