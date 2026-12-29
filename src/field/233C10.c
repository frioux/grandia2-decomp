#include "common.h"
#include "slots.h"

typedef struct  {
    s32 id;
    u8 pad4[0x3C];
    u16 refs;
} S233C10Tex;
typedef struct  {
    u8 pad0[8];
    S233C10Tex *tex;
} S233C10Entry;
typedef struct  {
    S233C10Entry *entries;
    s32 count;
} S233C10;
extern void TexMapIdRemove(s32);
extern void TexEntryClear(S233C10Tex *);

void TexListRelease(S233C10 *arg0) {
    S233C10Tex *tex;
    S233C10Entry *entry;
    s32 n;
    s32 i;
    n = arg0->count;
    for (i = 0; i < n; i++) {
        entry = &arg0->entries[i];
        tex = entry->tex;
        if (tex->refs >= 2) {
            tex->refs--;
        } else {
            TexMapIdRemove(tex->id);
            (*((void (**)(S233C10Tex *)) njReleaseTextureNumSlot))(tex);
            TexEntryClear(tex);
        }
    }
}
