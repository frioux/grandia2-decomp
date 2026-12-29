#include "common.h"
#include "slots.h"

typedef struct  {
    s32 state;
    s32 unk4;
    s32 time;
    char name[0x20];
    u8 unk2C;
    u8 levels[8];
    u8 unk35;
    u8 unk36[6];
} Slot17ADF0;
extern Slot17ADF0 *gCardFileList;

typedef struct  {
    u8 unk0[0x10];
    s32 time;
    char name[0x20];
    u8 unk34[0x54 - 0x34];
    struct {
        u8 unk0[0x46];
        u8 level;
        u8 unk47[0x25];
    } party[8];
    u8 unk3B4[0xD34 - 0x3B4];
    u8 unkD34;
    u8 unkD35[9];
    u8 unkD3E;
} Save17ADF0;
extern s32 CardWrongGameName();
extern void CardDrawRow();
extern s32 gCardSaveImage;
extern Save17ADF0 *gCardSaveContents;

void CardReadSlotSummary(s32 unused, s32 slot) {
    Slot17ADF0 *s = gCardFileList;
    s32 i;

    s += slot;
    switch (s->state) {
        case 0:
            if (CardWrongGameName(gCardSaveContents) == 0) {
            for (i = 0; i < 0x20; i++) {
                s->name[i] = 0;
            }
            (*((void (**)(char *, char *, s32)) memcpySlot))(s->name, gCardSaveContents->name, 0x20);
            s->time = gCardSaveContents->time;
            s->unk2C = gCardSaveContents->unkD34;
            s->unk35 = gCardSaveContents->unkD3E;
            for (i = 0; i < 8; i++) {
                s->levels[i] = gCardSaveContents->party[i].level;
            }
        } else {
            s->state = -0xBF;
        }
            break;
        case -255:
            CardDrawRow(slot + 0x1000, 0);
            break;
        case -253:
            CardDrawRow(slot + 0x2000, 0);
            break;
    }
    (*((void (**)(s32, s32, s32)) memsetSlot))(gCardSaveImage, 0, 0x2400);
}
