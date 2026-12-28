#include "common.h"
#include "field_map.h"

extern s32 D_0023952C;
extern s32 D_00239524;
extern s32 gFieldMapReads[];
extern u8 *D_00239500;
extern u8 *D_00239508;
extern s32 D_0023958C;
extern s32 D_00239594;
extern s32 D_0023A3D4;
extern s32 D_00247308;
extern s32 D_00239ED8;
extern s32 D_0023A1A8;
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern s32 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 read);
extern void *FieldReadData(s32 read);
extern s32 FieldReadSectors(s32 read);
extern s32 FieldReadFree(s32 read);
extern void FileChunkParse(void *, s32, s32);
extern void func_002093F8(void *);

s32 func_002002A0(s32);

/* Loads the two files of a map's second area, one step a call. */
s32 func_001FF1C0(void) {
    s32 handle;
    s32 sectors;
    u8 *buffer;
    PackedFile *packed;

    switch (D_0023952C) {
    case 0:
        gFieldMapReads[4] = FieldReadStart(0x81, 3, FieldHeapAlloc);
        gFieldMapReads[5] = FieldReadStart(0x81, 4, FieldHeapAlloc);
        D_0023952C++;
        break;
    case 1:
        handle = gFieldMapReads[4];
        if (FieldReadState(handle) != 2) {
            break;
        }
        sectors = FieldReadSectors(handle);
        D_00239508 = 0;
        if (sectors != 0) {
            buffer = FieldReadData(handle);
            packed = (PackedFile *)buffer;
            if (packed->magic == PACKED_MAGIC) {
                sectors = ((packed->size - 1) >> 11) + 1;
                buffer = FieldHeapAlloc(sectors << 11);
                (*(s32 (**)(void *, void *))0x103E30)(buffer, packed->data);
                FieldHeapFree(packed);
            }
            D_00239508 = buffer;
            D_00247308 = D_0023A3D4;
            FileChunkParse(buffer, D_00239594, D_00247308);
            func_002093F8(&D_00239ED8);
        }
        FieldReadFree(handle);
        D_0023952C++;
    case 2:
        handle = gFieldMapReads[5];
        if (FieldReadState(handle) != 2) {
            break;
        }
        sectors = FieldReadSectors(handle);
        D_00239500 = 0;
        if (sectors != 0) {
            buffer = FieldReadData(handle);
            packed = (PackedFile *)buffer;
            if (packed->magic == PACKED_MAGIC) {
                sectors = ((packed->size - 1) >> 11) + 1;
                buffer = FieldHeapAlloc(sectors << 11);
                (*(s32 (**)(void *, void *))0x103E30)(buffer, packed->data);
                FieldHeapFree(packed);
            }
            D_00239500 = buffer;
            D_00247308 = D_0023A3D4;
            FileChunkParse(buffer, D_0023958C, D_00247308);
            func_002093F8(&D_0023A1A8);
        }
        FieldReadFree(handle);
        D_0023952C = 0;
        if (D_00239524 != 0) {
            func_002002A0(D_00239524);
        }
        return 1;
    }
    return 0;
}
