#include "common.h"
#include "slots.h"

typedef struct {
    u32 tag;
    void *data;
    s32 unk8;
} FileChunk;

typedef struct {
    s32 count;
    FileChunk chunks[1];
} FileChunks;

typedef struct {
    s32 flags;
    f32 unk4;
} MapSetting;

typedef struct {
    u8 pad0[0x44];
} TexEntry;

typedef struct {
    s32 unk0;
    s32 unk4;
    TexEntry *tex;
} S249790;

extern u8 *gSaveTimeOfDayPtr;
extern s32 D_002395A4;
extern FileChunks *gFieldWorkBuffer;
extern s32 D_0023B290;
extern f32 D_0023B298;
extern f32 D_0023B29C;
extern f32 D_0023B2A0;
extern s8 D_0023B2B4;
extern FileChunks *D_00249784;
extern s32 D_00249788;
extern s32 D_0024978C;
extern S249790 D_00249790;
extern void FileChunkParse(void *, s32, FileChunks *);
extern s32 TexEntryLoad(void *);
extern void TexMapIdAdd(s32);
extern TexEntry *TexEntryFindOrFree(s32);

void func_00225C00(void *file) {
    FileChunk *chunk;
    FileChunk *end;
    s32 *data;
    s32 index;
    s32 found;
    s32 loaded;
    TexEntry *tex;
    s32 *bank;
    s32 unused[2];

    D_0023B298 = 712.0f;
    D_0023B29C = 512.0f;
    D_0023B2B4 = 16;
    D_0023B2A0 = 0.25f;
    D_0023B290 = 1;
    D_00249784 = gFieldWorkBuffer;
    FileChunkParse(file, D_002395A4, gFieldWorkBuffer);
    chunk = D_00249784->chunks;
    index = *gSaveTimeOfDayPtr;
    end = chunk + D_00249784->count;
    found = 0;
    loaded = 0;
    while (chunk < end) {
        if (chunk->tag == 0x48545344) {
            data = chunk->data;
            data = (s32 *) ((MapSetting *) data + index);
            if (((MapSetting *) data)->flags & 1) {
                D_0023B2B4 = ((u8 *) data)[2];
                D_0023B2A0 = 0.5f - ((MapSetting *) data)->unk4;
            }
            chunk++;
        }
        if (chunk->tag == 0x594D4D44) {
            chunk++;
            found++;
        } else if (chunk->tag == 0x58494247) {
            if (found == index) {
                data = chunk->data;
                D_00249788 = data[0];
                TexMapIdAdd(D_00249788);
                TexEntryLoad(data - 2);
                loaded = 1;
                break;
            }
            found++;
            chunk += 2;
        } else if (chunk->tag == 0x4332364C) {
            if (found == index) {
                data = chunk->data;
                bank = (*(s32 * (**) (s32)) memAllocSlot)(data[0]);
                (*(void (**)(s32 *, s32 *)) sysLzExpandSlot)(bank, data + 1);
                D_00249788 = bank[2];
                TexMapIdAdd(D_00249788);
                TexEntryLoad(bank);
                (*(void (**)(s32 *)) memFreeSlot)(bank);
                loaded = 1;
                break;
            }
            chunk++;
            found++;
        } else {
            chunk++;
        }
    }
    D_0023B290 = 0;
    if (loaded) {
        D_0023B290 = 1;
        tex = TexEntryFindOrFree(D_00249788);
        D_0024978C = (u32) ((u8 *) tex - (u8 *) **(TexEntry ***) 0x1020BC) / 0x44;
    }
    D_00249790.unk0 = 0;
    D_00249790.unk4 = 0;
    D_00249790.tex = tex;
}
