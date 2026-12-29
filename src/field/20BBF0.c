#include "common.h"
#include "slots.h"

extern s32 gFieldPartyTexBuffer;
extern s32 gFieldPartyTexSize;
extern s32 FieldAfsOpenRetry(s32, s32);
extern void FieldAfsReadStart(s32, s32, s32);
extern s32 FieldAfsGetState(s32);
extern s32 TexChunksLoadFree(s32, s32);

void FieldPartyTexLoad(s32 keep) {
    s32 unused[4];
    s32 file;
    s32 sectors;
    int new_var; /* matching quirk */
    s32 size;
    s32 buffer;
    void (*close)(s32);
    file = FieldAfsOpenRetry(0x82, 1);
    new_var = 0;
    sectors = (*((s32 (**)(s32)) afsGetSectorsSlot))(file);
    if (keep != new_var) {
  do { } while (new_var);
        size = sectors << 11;
        do {
            buffer = gFieldPartyTexBuffer;
            gFieldPartyTexSize = size;
        }
        while (new_var);
    } else {
        size = sectors << 11;
        buffer = memAlloc(size);
    }
    FieldAfsReadStart(file, sectors, buffer);
    while (FieldAfsGetState(file) != 3) {
    }
    (*((void (**)(s32)) afsCloseSlot))(file);
    if (keep == new_var) {
        keep = TexChunksLoadFree(buffer, size);
        ((void (*)(s32)) (*(void **) 0x101798))(buffer);
    }
}
