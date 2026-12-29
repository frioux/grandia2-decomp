#include "common.h"
#include "slots.h"

typedef struct  {
    s32 state;
    s32 unk4;
    s32 unk8;
    u8 name[0x20];
    u8 unk2C;
    u8 ids[8];
    u8 unk35;
    u8 pad36[6];
} S23A390;
typedef struct {
    u8 id;
    u8 pad1[0x6B];
} S205FC0Member;
typedef struct {
    u8 pad0[0x9A];
    S205FC0Member members[8];
} S205FC0Save;
extern S23A390 *gMenuSaveList;
extern u8 *gSaveImageData;
extern s32 gSaveFileBuffer;
extern s32 SaveNameDiffers(u8 *);
extern void SaveRowTextDraw(s32, s32);

void SaveSlotRead(void *unused, s32 slot) {
    S23A390 *s = gMenuSaveList;
    s32 i;
    s += slot;
    switch (s->state) {
        case 0:
            if (SaveNameDiffers(gSaveImageData) == 0) {
            for (i = 0; i < 0x20; i++) {
                s->name[i] = 0;
            }
            (*((void (**)(u8 *, u8 *, s32)) memcpySlot))(s->name, gSaveImageData + 0x14, 0x20);
            s->unk8 = *((s32 *) (gSaveImageData + 0x10));
            s->unk2C = gSaveImageData[0xD34];
            s->unk35 = gSaveImageData[0xD3E];
            for (i = 0; i < 8; i++) {
                                s->ids[i] = ((S205FC0Save *) gSaveImageData)->members[i].id;
            }
        } else {
            s->state = -0xBF;
        }
            break;
        case -0xFF:
            SaveRowTextDraw(slot + 0x1000, 0);
            break;
        case -0xFD:
            SaveRowTextDraw(slot + 0x2000, 0);
            break;
    }
    (*((void (**)(s32, s32, s32)) memsetSlot))(gSaveFileBuffer, 0, 0x2400);
}
