#include "common.h"

#define ALIGN4(x) (((x) & 3) ? ((x) & 0xFFFFFFFC) + 4 : (x))

typedef struct {
    u32 tag;
    s32 *data;
} FileChunk;

typedef struct {
    s32 count;
    FileChunk chunks[1];
} FileChunkList;

typedef struct {
    u8 pad0[2];
    s16 id;
    s8 kind;
    u8 state;
    u8 pad6[2];
    f32 scaleX;
    f32 scaleY;
    f32 unk10;
    u8 pad14[8];
    s32 durations[4];
    u32 frames[4];
} BgSprite;

typedef struct {
    s32 count;
} BgList;

extern s32 gFldBgFileSize;
extern FileChunkList *gFldBgChunkList;
extern s32 gFldBgHeapBlock;
extern BgList *gFldBgList;
extern FileChunkList *gFieldWorkBuffer;
extern s32 gFldBgDrawOn;
extern u8 gFldBgKindFrameCounts[];
extern void FileChunkParse(s32, s32, FileChunkList *);
extern BgSprite *FldBgGet(s32);

void FldBgLoadData(s32 base) {
    FileChunk *chunk;
    BgSprite *sprite;
    s32 *data;
    s32 chunks;
    s32 count;
    s32 total;
    s32 i;
    s32 word;
    s32 *p;
    s32 j;
    u32 at;

    gFldBgDrawOn = 1;
    gFldBgHeapBlock = base;
    gFldBgChunkList = gFieldWorkBuffer;
    FileChunkParse(base, gFldBgFileSize, gFldBgChunkList);
    chunk = gFldBgChunkList->chunks;
    chunks = gFldBgChunkList->count;
    while (chunks > 0) {
        if (chunk->tag == 0x44444742) {
            data = chunk->data;
            count = *data++;
            gFldBgList->count = count;
            for (i = 0; i < count; i++) {
                sprite = FldBgGet(i);
                word = *data++;
                sprite->id = word;
                sprite->kind = word >> 16;
                at = *data + base;
                at = ALIGN4(at);
                data++;
                total = gFldBgKindFrameCounts[sprite->kind];
                for (j = 0; j < total;) {
                    sprite->frames[j] = at;
                    sprite->durations[j] = *data++;
                    sprite->state = 2;
                    sprite->scaleY = 1.0f;
                    sprite->scaleX = 1.0f;
                    sprite->unk10 = 0.0f;
                    j++;
                    if (j >= total) {
                        break;
                    }
                    if (*(u32 *) at == 0x4332364C) {
                        at = at + ((s32 *) at)[1] + 8;
                        at = ALIGN4(at);
                    } else if (*(u32 *) at == 0x58494247) {
                        at = at + ((s32 *) at)[1] + 8;
                        at = at + ((s32 *) at)[1] + 8;
                    }
                }
                data += 4 - total;
                for (j = total; j < 4; j++) {
                    sprite->durations[j] = 0;
                }
            }
            break;
        }
    }
}
