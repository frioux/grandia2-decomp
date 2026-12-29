#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u32 tag;
    u8 *data;
    u32 unk8;
} Chunk;

typedef struct {
    s32 count;
    Chunk chunks[1];
} ChunkList;

#define mMemCopy32 (((void (**)(s32 *, void *, s32))njMemCopy32Slot)[0])

extern void *FieldHeapAlloc(s32 size);
extern s32 FieldHeapFree(void *block);
extern u8 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 read);
extern s32 FieldReadSectors(s32 read);
extern void *FieldReadData(s32 read);
extern s32 FieldReadFree(s32 read);
extern s32 FileChunkParse(void *data, s32 sectors, s32 arg);
extern s32 MenuMemberPanelsShow(s32 arg);
extern s32 MenuMemberPanelSetState(s32 a, s32 b, s32 c);

extern s8 gMenuPackStep;
extern u8 *gMenuPackModelChunk;
extern s32 gMenuPackRead;
extern ChunkList *gMenuPackChunks;
extern void *gMenuPackData;
extern s32 gFieldWorkBuffer;
extern MenuWindow gMenuWindowSlots[];

static inline void ClearWindows(void) {
    MenuWindow *window = gMenuWindowSlots;
    s32 i;

    for (i = 0; i < 4; i++, window++) {
        window->unk0 = 0;
    }
}
/* loads the menu's data file, one step a call; returns 1 when it is all there */
s32 MenuLoadResourcePack(void) {
    switch (gMenuPackStep) {
    case 1: {
        gMenuPackRead = FieldReadStart(0xA1, 0xB, FieldHeapAlloc);
        gMenuPackStep++;
        break;
    }
    case 2: {
        s32 read = gMenuPackRead;
        s32 sectors;
        void *data;

        if (FieldReadState(read) != 2) {
            break;
        }
        sectors = FieldReadSectors(read);
        data = FieldReadData(read);
        mMemCopy32(gMenuPackData, data, (sectors << 11) >> 5);
        FieldHeapFree(data);
        FieldReadFree(read);
        gMenuPackChunks = (ChunkList *)gFieldWorkBuffer;
        FileChunkParse(gMenuPackData, sectors, gFieldWorkBuffer);
        {
            ChunkList *list = gMenuPackChunks;

            if (list->count > 0) {
                s32 count = list->count;
                u32 *entry = (u32 *)list + 2;
                u8 *found = gMenuPackModelChunk;

                do {
                    if (entry[-1] == 0x4D434A4E) {
                        found = (u8 *)entry[0];
                    }
                    entry += 3;
                } while (--count != 0);
                gMenuPackModelChunk = found;
            }
        }
        gMenuPackStep++;
        break;
    }
    case 3: {
        MenuMemberPanelsShow(1);
        MenuMemberPanelSetState(4, 0x10, 1);
        ClearWindows();
        gMenuPackStep++;
        break;
    }
    case 0:
    case 4:
        gMenuPackStep++;
        break;
    }
    if (gMenuPackStep == 5) {
        gMenuPackStep = 0;
        return 1;
    }
    return 0;
}
