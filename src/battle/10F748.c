#include "common.h"
#include "battle.h"

extern void *BattleAlloc(s32 size);
extern u8 *RelocateByPof0(s32 *base, u8 *stream);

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
