/* score 3005 - loop and register shape of the sprite table parse */
#include "common.h"

typedef struct  {
    u32 tag;
    s32 data;
} S21F990Chunk;
typedef struct  {
    s32 count;
    S21F990Chunk chunks[1];
} S21F990File;
typedef struct  {
    u8 pad0[2];
    u16 id;
    s8 kind;
    u8 state;
    u8 pad6[2];
    f32 scaleX;
    f32 scaleY;
    f32 unk10;
    u8 pad14[8];
    s32 durations[4];
    s32 frames[4];
} S21F990Sprite;
extern s32 D_002395A8;
extern S21F990File *D_00239A04;
extern S21F990File *D_00249504;
extern s32 gFldBgHeapBlock;
extern s32 *gFldBgList;
extern s32 gFieldWorkBuffer;
extern s32 gFldBgDrawOn;
extern u8 D_0023B150[];
extern void FileChunkParse(s32, s32, s32);
extern S21F990Sprite *FldBgGet(s32);

void FldBgLoadData(s32 base) {
    S21F990File *file;
    s32 i;
    s32 n;
    s32 count;
    s32 *data;
    S21F990Sprite *sprite;
    u32 offset;
    s32 *p;
    s32 *stream;
    s32 total;
    s32 more;
    s32 j;
    file = (S21F990File *) gFieldWorkBuffer;
    gFldBgDrawOn = 1;
    gFldBgHeapBlock = base;
    D_00249504 = file;
    FileChunkParse(base, D_002395A8, (s32) file);
    n = D_00249504->count;
    while (n > 0) {
        do {
            if (D_00249504->chunks[0].tag != 0x44444742) {
                continue;
            }
        }
        while (0);
        data = (s32 *) D_00249504->chunks[0].data;
        count = *(data++);
        *gFldBgList = count;
        for (i = 0; i < count; i++) {
            sprite = FldBgGet(i);
            sprite->id = *data;
            sprite->kind = (*data) >> 16;
            data++;
            offset = (*data) + base;
            data++;
            if (offset & 3) {
                offset = (offset & (~3)) + 4;
            }
            total = D_0023B150[sprite->kind];
            stream = (s32 *) offset;
            if (total != 0) {
                sprite->frames[0] = offset;
                sprite->state = 2;
                sprite->durations[0] = *(data++);
                sprite->scaleX = 1.0f;
                sprite->scaleY = 1.0f;
                sprite->unk10 = 0.0f;
                for (j = 1; j < total; j++) {
                    if (stream[0] == 0x4332364C) {
                        offset = (((s32) stream) + stream[1]) + 8;
                        if (offset & 3) {
                            offset = (offset & (~3)) + 4;
                        }
                        stream = (s32 *) offset;
                    } else
                        if (stream[0] == 0x58494247) {
                        offset = (((s32) stream) + stream[1]) + 8;
                        offset = (offset + ((s32 *) offset)[1]) + 8;
                        stream = (s32 *) offset;
                    }
                    sprite->frames[j] = (s32) stream;
                    sprite->durations[j] = *(data++);
                    sprite->state = 2;
                    sprite->scaleX = 1.0f;
                    sprite->scaleY = 1.0f;
                    sprite->unk10 = 0.0f;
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
