// Parked: score 505. The fields of the transfer request and the pointers of the last loop are set up in another order.
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 unk0;
    s32 size;
} File183A00;
typedef struct  {
    u8 a;
    u8 b;
    s16 c;
    u8 e;
    u8 f;
    s16 g;
} Voice183A00;
typedef struct  {
    s16 id;
    s16 time;
} Request183A00;
typedef struct  {
    s32 unk0;
    u8 *buffer;
    s32 volume;
    Voice183A00 *voices;
    s32 count;
    Request183A00 requests[16];
} Sound183A00;
typedef struct  {
    s32 kind;
    s32 addr;
    s32 size;
    s32 data;
} Dma183A00;
extern Sound183A00 titleSndManager;
extern s32 func_00185190();
extern File183A00 *func_00185168();
extern u8 *func_00185278(s32);

s32 func_00183A00(void) {
    File183A00 *file;
    s32 i;
    s32 j;
    func_00185190(STR_0018EE10);
    file = func_00185168(STR_0018EE18, 0);
    if (file != ((void *) 0)) {
        s32 unused[4];
        Dma183A00 dma;
        s32 size;
        s32 data;
        (*((void (**)(File183A00 *, s32 *)) gdFsGetFileSizeSlot))(file, &size);
        (*((void (**)(File183A00 *, s32 *)) gdFsGetFileSctSizeSlot))(file, &data);
        dma.kind = 0;
        dma.data = data;
        dma.size = file->size;
        dma.addr = -1;
        (*((s32 (**)(File183A00 *, s32)) gdFsReqDrvReadSlot))(file, data);
        (*((void (**)(Dma183A00 *)) sdPrepare_3Slot))(&dma);
        (*((void (**)(File183A00 *)) gdFsCloseSlot))(file);
        for (i = 0; i < 0x14; i++) {
            njWaitVSync();
        }
    }
    titleSndManager.unk0 = 0;
    titleSndManager.buffer = func_00185278(0x1B00);
    titleSndManager.voices = (Voice183A00 *) func_00185278(0x800);
    titleSndManager.volume = 0x40;
    for (j = 0; j < 0x100; j++) {
        Voice183A00 *voice = &titleSndManager.voices[j];
        voice->g = 0;
        voice->a = 0;
        voice->b = 0;
        voice->c = 0;
        voice->f = 0;
        voice->e = 0;
    }
    titleSndManager.count = 0x10;
    {
        s16 *p = &titleSndManager.requests[0].id;
        s16 *q = &titleSndManager.requests[0].time;
        for (j = 0; j < 0x10; j++, p += 2, q += 2) {
            *p = -1;
            *q = 0;
        }
    }
    return 0;
}
