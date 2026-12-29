#include "common.h"
#include "slots.h"

typedef struct  {
    s32 unk0;
    s32 size;
} File17BEB0;
typedef struct  {
    u8 a;
    u8 b;
    s16 c;
    u8 e;
    u8 f;
    s16 g;
} Voice17BEB0;
typedef struct  {
    s16 id;
    s16 time;
} Request17BEB0;
typedef struct  {
    s32 unk0;
    u8 *buffer;
    s32 volume;
    Voice17BEB0 *voices;
    s32 count;
    Request17BEB0 requests[16];
} Sound17BEB0;
typedef struct  {
    s32 kind;
    s32 addr;
    s32 size;
    s32 data;
} Dma17BEB0;
extern char D_00183080[];
extern char D_00183088[];
extern Sound17BEB0 endingSndManager;
extern s32 EndingGdFsChangeDirRetry();
extern File17BEB0 *EndingGdFsOpen();
extern u8 *EndingHeapAlloc(s32);

s32 SoundInit(void) {
    File17BEB0 *file;
    s32 i;
    s32 j;
    EndingGdFsChangeDirRetry(D_00183080);
    file = EndingGdFsOpen(D_00183088, 0);
    if (file != ((void *) 0)) {
        s32 unused[4];
        Dma17BEB0 dma;
        s32 size;
        s32 data;
        (*((void (**)(File17BEB0 *, s32 *)) gdFsGetFileSizeSlot))(file, &size);
        (*((void (**)(File17BEB0 *, s32 *)) gdFsGetFileSctSizeSlot))(file, &data);
        (*((s32 (**)(File17BEB0 *, s32)) gdFsReqDrvReadSlot))(file, data);
        dma.kind = 0;
        dma.addr = -1;
        dma.size = file->size;
        dma.data = data;
        ((s32 (*)(Dma17BEB0 *)) *(s32 *) sdPrepare_3Slot)(&dma);
        (*((void (**)(File17BEB0 *)) gdFsCloseSlot))(file);
        for (i = 0; i < 0x14; i++) {
            njWaitVSync();
        }
    }
    endingSndManager.unk0 = 0;
    endingSndManager.buffer = EndingHeapAlloc(0x1B00);
    endingSndManager.voices = (Voice17BEB0 *) EndingHeapAlloc(0x800);
    endingSndManager.volume = 0x40;
    for (j = 0; j < 0x100; j++) {
        Voice17BEB0 *voice = &endingSndManager.voices[j];
        voice->a = 0;
        voice->b = 0;
        voice->c = 0;
        voice->e = 0;
        voice->f = 0;
        voice->g = 0;
    }
    endingSndManager.count = 0x10;
    {
        Sound17BEB0 *p = &endingSndManager;
        for (j = 0; j < 0x10; j++) {
            p->requests[j].id = -1;
            p->requests[j].time = 0;
        }
    }
    return 0;
}
