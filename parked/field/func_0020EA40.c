/* score 4010 - 3 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

typedef struct {
    u32 tag;
    void *data;
    s32 unk8;
} S20EA40Chunk;

typedef struct {
    s32 count;
    S20EA40Chunk chunks[1];
} S20EA40File;

typedef struct {
    u32 count;
    u32 ids[1];
} S20EA40Ids;

typedef struct {
    s32 index;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    void *unk14;
} S20EA40Entry;

typedef struct {
    u32 count;
    s32 slots[1];
} S23A918;

extern S20EA40File *D_00248F68;
extern s32 *gFieldWorkBuffer;
extern s32 gFldTreasurePool;
extern S20EA40Ids *D_0023AD1C;
extern s32 D_0023AD20;
extern u32 *D_0023AD4C;
extern S23A918 D_0023A918;
extern void FileChunkParse(void);
extern void MdlPoolSelect(s32 *);
extern void ChrModelRemapTextureIds(void *, u32 *, u32);
extern S20EA40Entry *func_0020ECD0(void *, s32);

void func_0020EA40(void) {
    S20EA40Entry *entry;
    s32 pos;
    s32 n;
    s32 i;
    u32 j;
    u32 k;

    D_00248F68 = (S20EA40File *)gFieldWorkBuffer;
    pos = 0;
    n = 0;
    FileChunkParse();
    MdlPoolSelect(&gFldTreasurePool);
    for (i = 0; i < D_00248F68->count; i++) {
        if (D_00248F68->chunks[pos].tag == 0x594D4D44) {
            pos++;
            n++;
        }
        if (D_00248F68->chunks[pos].tag == 0x4C584947) {
            D_0023AD1C = D_00248F68->chunks[pos].data;
            pos++;
        }
        if (D_00248F68->chunks[pos].tag == 0x4D434A4E) {
            void *data = D_00248F68->chunks[pos].data;

            pos++;
            if (D_0023AD1C != 0) {
                for (j = 0; j < D_0023AD1C->count; j++) {
                    for (k = 0; k < D_0023A918.count; k++) {
                        if (D_0023AD1C->ids[j] == D_0023A918.slots[k]) {
                            D_0023AD4C[j] = k;
                            break;
                        }
                    }
                }
                *D_0023AD4C = D_0023AD1C->count;
                ChrModelRemapTextureIds(data, D_0023AD4C, D_0023AD1C->count);
            }
            D_0023AD1C = 0;
            entry = func_0020ECD0(data, D_0023AD20);
            entry->index = n;
            n++;
            entry->unkC = 0;
            entry->unk10 = 0;
        }
        if (D_00248F68->chunks[pos].tag == 0x5F53434D) {
            s16 *extra = D_00248F68->chunks[pos].data;

            if (*extra == 0) {
                entry->unk14 = 0;
            } else {
                entry->unk14 = extra;
            }
            pos++;
        }
    }
}
