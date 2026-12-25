/* Score 195: the registers of the chunk pointer and of the window-clearing loop. Needs its jump table (0x242350). */
#include "common.h"
#include "field_draw.h"

typedef struct {
    u32 tag;
    u8 *data;
    u32 unk8;
} Chunk;

typedef struct {
    s32 count;
    Chunk chunks[1];
} ChunkList;

#define mMemCopy32 (((void (**)(void *, void *, s32))0x1007B4)[0])

extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern s32 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 read);
extern s32 FieldReadSectors(s32 read);
extern void *FieldReadData(s32 read);
extern s32 FieldReadFree(s32 read);
extern void func_00233048(void *data, s32 sectors, s32 arg);
extern void func_001BD3C8(s32 arg);
extern void func_001BD3F0(s32 a, s32 b, s32 c);

extern s8 D_00238260;
extern u8 *D_00238264;
extern s32 D_00246B98;
extern ChunkList *D_00246AC8;
extern void *D_00236E38;
extern s32 D_0023A3D4;
extern MenuWindow D_002378C8[];

static inline void ClearWindows(void) {
    MenuWindow *window = D_002378C8;
    s32 i;

    for (i = 0; i < 4; i++, window++) {
        window->unk0 = 0;
    }
}
/* loads the menu's data file, one step a call; returns 1 when it is all there */
s32 func_001BEE50(void) {
    switch (D_00238260) {
    case 1: {
        D_00246B98 = FieldReadStart(0xA1, 0xB, FieldHeapAlloc);
        D_00238260++;
        break;
    }
    case 2: {
        s32 read = D_00246B98;
        s32 sectors;
        void *data;

        if (FieldReadState(read) != 2) {
            break;
        }
        sectors = FieldReadSectors(read);
        data = FieldReadData(read);
        mMemCopy32(D_00236E38, data, (sectors << 11) >> 5);
        FieldHeapFree(data);
        FieldReadFree(read);
        D_00246AC8 = (ChunkList *)D_0023A3D4;
        func_00233048(D_00236E38, sectors, D_0023A3D4);
        {
            ChunkList *list = D_00246AC8;

            if (list->count > 0) {
                s32 count = list->count;
                u32 *entry = (u32 *)list + 2;
                u8 *found = D_00238264;

                do {
                    if (entry[-1] == 0x4D434A4E) {
                        found = (u8 *)entry[0];
                    }
                    entry += 3;
                } while (--count != 0);
                D_00238264 = found;
            }
        }
        D_00238260++;
        break;
    }
    case 3: {
        func_001BD3C8(1);
        func_001BD3F0(4, 0x10, 1);
        ClearWindows();
        D_00238260++;
        break;
    }
    case 0:
    case 4:
        D_00238260++;
        break;
    }
    if (D_00238260 == 5) {
        D_00238260 = 0;
        return 1;
    }
    return 0;
}
