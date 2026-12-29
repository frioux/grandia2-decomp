/* Looks at the memory cards for the title menu, without showing anything. */
#include "common.h"
#include "slots.h"
#include "card.h"

/* bit `port` of a byte each: a card, room for a save, a save of the game */
#define CARD_SAVE_ROOM 0x82   /* clusters a new save needs */

extern CardPort *CardGetPort(s32);
extern s32 CardStartMount();
extern s32 CardClosePort();
extern s32 CardUpdate();
extern s32 CardFileName();
extern s32 CardGetState();
extern s32 gTitleDebugMenu;

/* sets the flags for port `port`, or for both with 0xFF */
void CardCheckPorts(s32 port, s32 *flags) {
    u8 stat[0x20];
    u8 name[0x10];
    s32 count;
    s32 i;
    s32 end;
    CardPort *card;
    s32 n;

    count = CARD_SAVES;
    if (gTitleDebugMenu != 0) {
        count = CARD_DEBUG_SAVES;
    }
    if (port != 0xFF) {
        i = port;
        end = i + 1;
    } else {
        i = 0;
        end = CARD_PORTS;
    }
    mcInit(0, 0, 0, 0);
    for (; i < end; i++) {
        card = CardGetPort(i);
        *flags &= ~(0x10101 << i);
        if (card->ready == 1) {
            if ((u32)card->fileCount <= 0xFFFEFFFFU) {
                *flags |= 1 << i;
                CardStartMount(i);
                do {
                    CardUpdate(i, 0);
                } while (CardGetState() != CARD_DONE);
                card = CardGetPort(i);
                if (card->diskInfo.freeClusters >= CARD_SAVE_ROOM || card->formatted == 0) {
                    *flags |= 1 << (i + 8);
                }
                for (n = 0; n < count; n++) {
                    CardFileName(n & 0xFF, name);
                    if (mcGetFileInfo(i, name, stat) == 0) {
                        *flags |= 1 << (i + 16);
                        n = count;
                    }
                }
                CardClosePort(i);
                do {
                    CardUpdate(i, 0);
                } while (CardGetState() != CARD_DONE);
            } else {
                goto clear;
            }
        }
        if ((u32)card->fileCount > 0xFFFEFFFFU) {
        clear:
            card->ready = 0;
            card->workSize = 0;
            card->fileCount = 0;
        }
    }
}
