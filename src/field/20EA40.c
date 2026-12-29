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
extern S20EA40File *gFieldWorkBuffer;
extern s32 D_0023A1F0;
extern S20EA40Ids *D_0023AD1C;
extern s32 D_0023AD20;
extern S20EA40Ids *D_0023AD4C;
extern S23A918 D_0023A918;
extern void FileChunkParse(void *, s32, void *);
extern s32 MdlPoolSelect(s32 *);
extern void ChrModelRemapTextureIds(void *, S20EA40Ids *);
extern S20EA40Entry *func_0020ECD0(void *, s32);

void func_0020EA40(void *data, s32 size) {
    S20EA40Entry *entry;
    s32 chunk;
    s32 id;
    void *model;
    u32 i;
    u32 j;

    D_00248F68 = gFieldWorkBuffer;
    chunk = 0;
    id = 0;
    FileChunkParse(data, size, D_00248F68);
    MdlPoolSelect(&D_0023A1F0);
    for (i = 0; (s32) i < D_00248F68->count; i++) {
        if (D_00248F68->chunks[chunk].tag == 0x594D4D44) {
            chunk++;
            id++;
        }
        if (D_00248F68->chunks[chunk].tag == 0x4C584947) {
            D_0023AD1C = D_00248F68->chunks[chunk].data;
            chunk++;
        }
        if (D_00248F68->chunks[chunk].tag == 0x4D434A4E) {
            model = D_00248F68->chunks[chunk].data;
            if (D_0023AD1C != NULL) {
                for (i = 0; i < D_0023AD1C->count; i++) {
                    for (j = 0; j < D_0023A918.count; j++) {
                        if (D_0023AD1C->ids[i] == D_0023A918.slots[j]) {
                            D_0023AD4C->ids[i] = j;
                            break;
                        }
                    }
                }
                D_0023AD4C->count = D_0023AD1C->count;
                ChrModelRemapTextureIds(model, D_0023AD4C);
            }
            D_0023AD1C = NULL;
            entry = func_0020ECD0(model, D_0023AD20);
            entry->index = id;
            id++;
            entry->unkC = 0;
            entry->unk10 = 0;
            chunk++;
        }
        if (D_00248F68->chunks[chunk].tag == 0x5F53434D) {
            if (*(s16 *) D_00248F68->chunks[chunk].data == 0) {
                entry->unk14 = NULL;
            } else {
                entry->unk14 = D_00248F68->chunks[chunk].data;
            }
            chunk++;
        }
    }
}
