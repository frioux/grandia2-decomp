/* score 595 - near miss, registers or instruction order differ */
#include "common.h"
#include "slots.h"

typedef struct  {
    u32 tag;
    u8 *data;
    s32 unk8;
} S225C00Chunk;
typedef struct  {
    s32 count;
    S225C00Chunk chunks[1];
} S225C00File;
typedef struct  {
    s32 flags;
    f32 unk4;
} S225C00Setting;
extern u8 *gSaveTimeOfDayPtr;
extern s32 D_002395A4;
extern s32 gFieldWorkBuffer;
extern s32 D_0023B290;
extern f32 D_0023B298;
extern f32 D_0023B29C;
extern f32 D_0023B2A0;
extern s8 D_0023B2B4;
extern S225C00File *D_00249784;
extern s32 D_00249788;
extern s32 D_0024978C;
extern s32 D_00249790[4];
extern void FileChunkParse(s32, s32, s32);
extern void TexMapIdAdd(s32);
extern void TexEntryLoad(void *);
extern u8 *TexEntryFindOrFree(s32);

void func_00225C00(s32 arg0) {
    S225C00Chunk *chunk;
    S225C00Chunk *end;
    u8 *data;
    s32 index;
    s32 found;
    s32 loaded;
    u8 *bank;
    s32 unused[8];
    s32 *temp_new;
    D_0023B298 = 712.0f;
    D_0023B29C = 512.0f;
    D_0023B2B4 = 16;
    D_0023B2A0 = 0.25f;
    D_0023B290 = 1;
    D_00249784 = (S225C00File *) gFieldWorkBuffer;
    FileChunkParse(arg0, D_002395A4, gFieldWorkBuffer);
    chunk = D_00249784->chunks;
    index = gSaveTimeOfDayPtr[0];
    end = chunk + D_00249784->count;
    found = 0;
    temp_new = (s32 *) (bank + 8);
    loaded = 0;
    while (chunk < end) {
        if (chunk->tag == 0x48545344) {
            S225C00Setting *setting = (S225C00Setting *) (chunk->data + (index * 8));
            loaded = setting->flags;
            if (loaded & 1) {
                D_0023B2B4 = ((u8 *) setting)[2];
                D_0023B2A0 = 0.5f - setting->unk4;
            }
            chunk++;
        }
        if (chunk->tag == 0x594D4D44) {
            chunk++;
            found++;
        } else
            if (chunk->tag == 0x58494247) {
            if (found == index) {
                data = chunk->data;
                D_00249788 = *((s32 *) data);
                TexMapIdAdd(D_00249788);
                TexEntryLoad(data - 8);
                loaded = 1;
                break;
            }
            found++;
            chunk += 2;
        } else
            if (chunk->tag == 0x4332364C) {
            if (found == index) {
                data = chunk->data;
                bank = (*((u8 *(**)(s32)) memAllocSlot))(*((s32 *) data));
                (*((void (**)(u8 *, u8 *)) sysLzExpandSlot))(bank, data + 4);
                D_00249788 = *temp_new;
                TexMapIdAdd(D_00249788);
                TexEntryLoad(bank);
                (*((void (**)(u8 *)) memFreeSlot))(bank);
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
        u8 *info;
        D_0023B290 = 1;
        info = TexEntryFindOrFree(D_00249788);
        do {
        }
        while (0);
        D_0024978C = ((u32) (info - (*(*((u8 ***) 0x1020BC))))) / 0x44;
    }
    D_00249790[0] = 0;
    D_00249790[2] = (s32) bank;
    D_00249790[1] = 0;
}
