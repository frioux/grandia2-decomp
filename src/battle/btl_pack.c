/* Unpacking what a battle loads: POF0 relocation, chunk files, texture lists, pack entries. */
#include "common.h"
#include "battle.h"
#include "slots.h"
#include "btl_actor.h"

typedef struct {
    u8 data[0x2C];
} Image0010F878;

typedef struct {
    s32 name;
    s32 unk4;
    s32 unk8;
} Texture0010F878;

typedef struct {
    Texture0010F878 *textures;
    s32 count;
} TextureList0010F878;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} Header0010F878;

extern void *BattleAlloc(s32 size);

u8 *PackEntry(s32 *table, s32 i);

/* Turns the offsets a pointer list names into addresses (the Ninja POF0 format).
 * Returns the end of the list, or 0 when it is broken. */
u8 *RelocateByPof0(u32 *base, u8 *list) {
    u32 *p;
    s32 count;
    u8 code;
    s32 offset;
    u32 *start;

    list += 4;
    p = base;
    count = *(s32 *)list;
    start = p;
    list += 4;
    while (count != 0) {
        code = *list;
        switch (code & 0xC0) {
        case 0x40:
            list++;
            count--;
            p += code & 0x3F;
            break;
        case 0x80:
            list++;
            p += *list++ | ((code & 0x3F) << 8);
            count -= 2;
            break;
        case 0xC0:
            list++;
            offset = (code & 0x3F) << 24;
            offset += *list++ << 16;
            offset += *list++ << 8;
            offset += *list++;
            count -= 4;
            p += offset;
            break;
        default:
            return 0;
        }
        if (*p != 0) {
            *p += (u32)start;
        }
    }
    return list;
}

void *BtlChunkUnpackAlloc(u8 **stream) {
    u8 *p = *stream;
    u8 *end;
    s32 size;
    void *block;

    p += 4;
    size = *((s32 *)p)++;
    end = p + size;
    size = (u32)(size + 3) >> 2;
    block = BattleAlloc(size * 4);
    mMemCopy4(block, p, size);
    RelocateByPof0(block, end);
    end += 4;
    size = *((s32 *)end)++;
    *stream = end + size;
    return block;
}

void BtlChunkUnpack(u8 **stream, void *dest) {
    u8 *p = *stream;
    u8 *end;
    s32 size;

    p += 4;
    size = *((s32 *)p)++;
    end = p + size;
    mMemCopy4(dest, p, (u32)(size + 3) >> 2);
    RelocateByPof0(dest, end);
    end += 4;
    size = *((s32 *)end)++;
    *stream = end + size;
}

void BtlTexListLoadPack(void *pack, TextureList0010F878 *list) {
    Header0010F878 header;
    s32 magic;
    Image0010F878 *image;
    Image0010F878 *images;
    Texture0010F878 *texture;
    s32 count;
    u32 *flags;

    count = list->count;
    texture = list->textures;
    images = (*(Image0010F878 *(**)(s32))memAllocSlot)(count * sizeof(Image0010F878));
    for (image = images; count > 0; count--, image++, texture++) {
        (*(void (**)(void *, void *, s32, s32, s32))njSetTextureInfoSlot)(image, PackEntry(pack, texture->name), 0, 0, 0);
        flags = njLoadPvrHeader(&header, &magic, *(s32 *)image);
        if (flags != 0 && (u32)(magic - 0x22814) < 2) {
            flags -= 2;
            *flags |= 0x8000;
        }
        (*(void (**)(void *, void *, s32, s32))njSetTextureNameSlot)(texture, image, 0, 0x40000000);
    }
    (*(void (**)(TextureList0010F878 *))njLoadTextureSlot)(list);
    memFree(images);
    NO_TAIL_CALL();
}

u8 *PackEntry(s32 *table, s32 i) {
    if (i >= table[0]) {
        return (u8 *)table;
    }
    return (u8 *)table + table[i * 2 + 1];
}

void *PackEntryCopy(s32 *table, s32 i) {
    s32 size;
    void *block;

    if (i >= table[0] || (size = table[i * 2 + 2]) == 0) {
        return 0;
    }
    block = BattleAlloc(size);
    mMemCopy32(block, PackEntry(table, i), size / 32 + 0);
    return block;
}
