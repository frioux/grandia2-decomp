#include "common.h"
#include "slots.h"

extern s32 FieldStaticAlloc32(s32);
extern s32 func_0020E648();
extern s32 func_0020E680(s32);
extern s32 D_0023AD4C;
extern s32 D_00248F70;

void func_0020E700(void) {
    s32 temp_v0;

    func_0020E648();
    temp_v0 = FieldStaticAlloc32(0x10000);
    func_0020E680(temp_v0);
    D_0023AD4C = temp_v0 + 0xFF00;
}

s32 func_0020E748(void) {
    return D_00248F70;
}

typedef struct  {
    u32 magic;
    s32 size;
    s32 value;
} S20E758Chunk;
typedef struct  {
    u8 pad0[8];
    s32 buffer;
} S20E758Tex;
typedef struct  {
    s32 count;
    s32 ids[1];
} S23A918;
extern S23A918 D_0023A918;
extern s32 gFldTreasurePool[];
extern s32 D_0023AD20;
extern s32 TexEntryLoad(void *);
extern void MdlPoolSelect(void *);
extern s32 func_00234278(void *);

void func_0020E758(u8 *data, s32 size) {
    u8 *end = data + size;
    S20E758Chunk *chunk;
    S20E758Tex *tex;
    s32 n;
    D_0023A918.count = 0;
    while ((data < end) && ((*((u32 *) data)) != 0)) {
        chunk = (S20E758Chunk *) data;
        if (chunk->magic == 0x58494247) {
            n = D_0023A918.count;
            D_0023A918.count = n + 1;
            D_0023A918.ids[n] = chunk->value;
            TexEntryLoad(chunk);
        }
        if (chunk->magic == 0x4332364C) {
            tex = (*((S20E758Tex *(**)(s32)) memAllocSlot))(chunk->value);
            (*((void (**)(S20E758Tex *, void *)) sysLzExpandSlot))(tex, chunk + 1);
            n = D_0023A918.count;
            D_0023A918.count = n + 1;
            D_0023A918.ids[n] = tex->buffer;
            TexEntryLoad(tex);
            (*((void (**)(S20E758Tex *)) memFreeSlot))(tex);
        }
        data = (data + chunk->size) + 8;
    }
    MdlPoolSelect(gFldTreasurePool);
    D_0023AD20 = func_00234278(&D_0023A918);
}

typedef struct  {
    s32 first;
    s32 second;
} S248F60;
extern u32 D_0023A910;
extern s32 gFieldWorkBuffer;
extern s32 D_00248F68;
extern S248F60 D_00248F60;
extern s32 FieldReadStart(s32, s32, void *);
extern s32 FieldReadState(s32);
extern s32 FieldReadSectors(s32);
extern u8 *FieldReadData(s32);
extern s32 FieldReadFree(s32);
extern void *FieldHeapAlloc(s32);
extern void FieldHeapFree(void *);
extern void func_0020E758(u8 *, s32);
extern void func_0020EA40(u8 *, s32);

s32 func_0020E8B8(void) {
    s32 handle;
    s32 sectors;
    u8 *data;
    switch (D_0023A910) {
        case 0:
            D_00248F68 = gFieldWorkBuffer;
            D_00248F60.first = FieldReadStart(0x82, 2, FieldHeapAlloc);
            D_00248F60.second = FieldReadStart(0x82, 3, func_0020E748);
            D_0023A910++;
            break;
        case 1:
            handle = D_00248F60.first;
            if (FieldReadState(handle) != 2) {
            break;
        }
            sectors = FieldReadSectors(handle);
            if (sectors != 0) {
            data = FieldReadData(handle);
            func_0020E758(data, sectors << 11);
            FieldHeapFree(data);
        }
            FieldReadFree(handle);
            D_0023A910++;
        case 2:
            handle = D_00248F60.second;
            if (FieldReadState(handle) != 2) {
            break;
        }
            sectors = FieldReadSectors(handle);
            if (sectors != 0) {
            func_0020EA40(FieldReadData(handle), sectors << 11);
        }
            FieldReadFree(handle);
            D_0023A910 = 0;
            return 1;
    }
    return 0;
}
