#include "field_map.h"

/* The map's files, one step of the load per call: docs/map-loading.md. The
archive is opened as AFS partition 0x81 and its entries are read in this
order: 0 (the data block), 5, 1, 2, 3, 4, 6. */

extern char gFieldArchiveName[];
extern u8 D_00247338[]; /* the partition's table of contents */
extern s32 gFieldMapReads[];
extern u32 D_00247304;
extern u8 *D_00247300;
extern u8 *gFieldMapData;
extern s32 D_00247308;
extern s8 gFieldMapStep;
extern s8 D_00239531;
extern s32 gFieldMapWait;
extern s32 gFieldCacheState;
extern s32 gFieldCacheMap;
extern u8 *gFieldCache;
extern u8 *D_00239504;
extern u8 *D_002394FC;
extern u8 *D_00239500;
extern u8 *D_00239508;
extern s32 gFieldMapVersion;
extern s32 D_00239590;
extern s32 D_00239594;
extern s32 D_00239588;
extern s32 D_0023958C;
extern u32 D_0023959C;
extern s32 D_002395A0;
extern s32 D_002395A4;
extern s32 D_002395A8;
extern s32 D_0023A3D4;
extern void *D_0023A350;
extern s32 D_00239ED8;
extern s32 D_0023A1A8;
extern s32 gFieldMap;

extern char D_002446D8[]; /* the archive extension */
extern s32 FieldMapName(s32 map, char *out);
extern void func_001FF060(void);
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern s32 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 read);
extern void *FieldReadData(s32 read);
extern s32 FieldReadSectors(s32 read);
extern s32 FieldReadFree(s32 read);
extern void *FieldArenaAlloc(s32 size);
extern void FieldClearWords(void *dst, s32 size);
extern void func_00234088(void *, s32);
extern void FileChunk8List(void *, s32, s32);
extern void FileChunkParse(void *, s32, s32);
extern void func_001FFDA0(void *, s32);
extern void func_002093F8(void *);
extern void func_002000E0(s32);
extern void func_0019CAB0(void *);
extern void FieldMapSetup(void);

s32 FieldMapLoad(s32 map) {
    s32 handle;
    s32 sectors;
    u8 *data;
    u8 *buffer;
    u8 *file;
    PackedFile *packed;

    switch (gFieldMapStep) {
    case 0:
            if (gFieldMapWait != 0) {
                gFieldMapWait--;
                break;
            }
            FieldMapName(map, gFieldArchiveName);
            (*(s32 (**)(char *, char *)) 0x1019A8)(gFieldArchiveName, D_002446D8);
            (*(s32 (**)(void *)) 0x1003A4)(D_0023A350);
            if ((*(s32 (**)(s32, char *, u8 *, s32)) 0x100030)(0x81, gFieldArchiveName, D_00247338, 9) != 0) {
                gFieldMapWait = 30;
                break;
            }
            gFieldMapWait = 0;
            gFieldMapStep++;
    case 1:
            gFieldMapReads[0] = FieldReadStart(0x81, 0, FieldHeapAlloc);
            gFieldMapReads[1] = FieldReadStart(0x81, 5, FieldHeapAlloc);
            if (!(gFieldCacheState & 1) || gFieldCacheMap != map) {
                func_001FF060();
                gFieldMapReads[2] = FieldReadStart(0x81, 1, FieldHeapAlloc);
            } else {
                sectors = ((D_00239590 - 1) >> 11) + 1;
                D_00247300 = FieldHeapAlloc(sectors << 11);
                (*(s32 (**)(void *, void *, s32)) 0x1007C0)(D_00247300, D_00239504, (sectors << 11) >> 5);
                D_00247304 = D_00239590;
            }
            gFieldMapReads[3] = FieldReadStart(0x81, 2, FieldHeapAlloc);
            gFieldMapReads[4] = FieldReadStart(0x81, 3, FieldHeapAlloc);
            gFieldMapReads[5] = FieldReadStart(0x81, 4, FieldHeapAlloc);
            gFieldMapReads[6] = FieldReadStart(0x81, 6, FieldHeapAlloc);
            gFieldMapStep++;
            break;
    case 2:
            handle = gFieldMapReads[0];
            if (FieldReadState(handle) != 2) {
                break;
            }
            sectors = FieldReadSectors(handle);
            data = FieldReadData(handle);
            file = data;
            packed = (PackedFile *) data;
            if (packed->magic == PACKED_MAGIC) {
                sectors = ((packed->size - 1) >> 11) + 1;
                buffer = FieldArenaAlloc(sectors << 11);
                FieldClearWords(buffer, sectors << 11);
                (*(s32 (**)(void *, void *)) 0x103E30)(buffer, packed->data);
            } else {
                buffer = FieldArenaAlloc(sectors << 11);
                (*(s32 (**)(void *, void *, s32)) 0x1007C0)(buffer, data, (sectors << 11) >> 5);
            }
            FieldHeapFree(file);
            gFieldMapData = buffer;
            gFieldMapVersion = ((s32 *) buffer)[1];
            D_002395A0 = ((s32 *) buffer)[0x100 / 4];
            D_00239590 = ((s32 *) buffer)[0xF0 / 4];
            D_00239594 = ((s32 *) buffer)[0xF4 / 4];
            D_00239588 = ((s32 *) buffer)[0xF8 / 4];
            D_0023958C = ((s32 *) buffer)[0xFC / 4];
            D_002395A4 = ((s32 *) buffer)[0x108 / 4];
            D_002395A8 = ((s32 *) buffer)[0x110 / 4];
            FieldReadFree(handle);
            D_00239531 = 0;
            gFieldMapStep++;
            break;
    case 3:
            handle = gFieldMapReads[1];
            if (FieldReadState(handle) != 2) {
                break;
            }
            if (FieldReadSectors(handle) != 0) {
                u8 *extra = FieldReadData(handle);
                func_00234088(extra, D_002395A0);
                FieldHeapFree(extra);
            }
            FieldReadFree(handle);
            gFieldMapStep++;
            break;
    case 4:
            if (gFieldCacheState != 0 && map == gFieldCacheMap) {
                buffer = FieldArenaAlloc(D_0023959C);
                D_00239504 = buffer;
                sectors = ((D_0023959C - 1) >> 11) + 1;
                (*(void (**)(void *, void *, s32)) 0x1007C0)(buffer, gFieldCache, (sectors << 11) >> 5);
                sectors = ((D_00247304 - 1) >> 11) + 1;
                (*(void (**)(void *, void *, s32)) 0x1007C0)(gFieldCache, D_00247300, (sectors << 11) >> 5);
                D_0023959C = D_00247304;
                FieldHeapFree(D_00247300);
                D_00247308 = D_0023A3D4;
                FileChunk8List(D_00239504, D_00239590, D_00247308);
                func_001FFDA0(&D_00239ED8, D_00247308);
                gFieldCacheMap = gFieldMap;
                gFieldMapStep++;
                break;
            }
            handle = gFieldMapReads[2];
            if (FieldReadState(handle) != 2) {
                break;
            }
            sectors = FieldReadSectors(handle);
            if (sectors != 0) {
                data = FieldReadData(handle);
                file = data;
                packed = (PackedFile *) data;
                if (packed->magic == PACKED_MAGIC) {
                    sectors = ((packed->size - 1) >> 11) + 1;
                    buffer = FieldArenaAlloc(sectors << 11);
                    FieldClearWords(buffer, sectors << 11);
                    (*(s32 (**)(void *, void *)) 0x103E30)(buffer, packed->data);
                } else {
                    buffer = FieldArenaAlloc(sectors << 11);
                    (*(s32 (**)(void *, void *, s32)) 0x1007C0)(buffer, data, (sectors << 11) >> 5);
                }
                FieldHeapFree(file);
                D_00239504 = buffer;
                D_00247308 = D_0023A3D4;
                FileChunkParse(buffer, D_00239590, D_00247308);
                func_001FFDA0(&D_00239ED8, D_00247308);
            }
            FieldReadFree(handle);
            gFieldMapStep++;
            break;
    case 5:
            handle = gFieldMapReads[3];
            if (FieldReadState(handle) != 2) {
                break;
            }
            sectors = FieldReadSectors(handle);
            if (sectors != 0) {
                data = FieldReadData(handle);
                file = data;
                packed = (PackedFile *) data;
                if (packed->magic == PACKED_MAGIC) {
                    sectors = ((packed->size - 1) >> 11) + 1;
                    buffer = FieldArenaAlloc(sectors << 11);
                    FieldClearWords(buffer, sectors << 11);
                    (*(s32 (**)(void *, void *)) 0x103E30)(buffer, packed->data);
                } else {
                    buffer = FieldArenaAlloc(sectors << 11);
                    (*(s32 (**)(void *, void *, s32)) 0x1007C0)(buffer, data, (sectors << 11) >> 5);
                }
                FieldHeapFree(file);
                D_002394FC = buffer;
                D_00247308 = D_0023A3D4;
                FileChunkParse(buffer, D_00239588, D_00247308);
                func_001FFDA0(&D_0023A1A8, D_00247308);
            }
            FieldReadFree(handle);
            gFieldMapStep++;
            break;
    case 6:
            handle = gFieldMapReads[4];
            if (FieldReadState(handle) != 2) {
                break;
            }
            if (FieldReadSectors(handle) != 0) {
                buffer = FieldReadData(handle);
                packed = (PackedFile *) buffer;
                if (packed->magic == PACKED_MAGIC) {
                    sectors = ((packed->size - 1) >> 11) + 1;
                    buffer = FieldHeapAlloc(sectors << 11);
                    FieldClearWords(buffer, sectors << 11);
                    (*(s32 (**)(void *, void *)) 0x103E30)(buffer, packed->data);
                    FieldHeapFree(packed);
                }
                D_00239508 = buffer;
                D_00247308 = D_0023A3D4;
                FileChunkParse(buffer, D_00239594, D_00247308);
                func_002093F8(&D_00239ED8);
                func_002000E0(D_00247308);
            }
            FieldReadFree(handle);
            gFieldMapStep++;
            break;
    case 7:
            handle = gFieldMapReads[5];
            if (FieldReadState(handle) != 2) {
                break;
            }
            if (FieldReadSectors(handle) != 0) {
                buffer = FieldReadData(handle);
                packed = (PackedFile *) buffer;
                if (packed->magic == PACKED_MAGIC) {
                    sectors = ((packed->size - 1) >> 11) + 1;
                    buffer = FieldHeapAlloc(sectors << 11);
                    FieldClearWords(buffer, sectors << 11);
                    (*(s32 (**)(void *, void *)) 0x103E30)(buffer, packed->data);
                    FieldHeapFree(packed);
                }
                D_00239500 = buffer;
                D_00247308 = D_0023A3D4;
                FileChunkParse(buffer, D_0023958C, D_00247308);
                func_002093F8(&D_0023A1A8);
                func_002000E0(D_00247308);
            }
            FieldReadFree(handle);
            gFieldMapStep++;
            break;
    case 8:
            handle = gFieldMapReads[6];
            if (FieldReadState(handle) != 2) {
                break;
            }
            if (FieldReadSectors(handle) != 0) {
                u8 *extra = FieldReadData(handle);
                func_0019CAB0(extra);
                FieldHeapFree(extra);
            }
            FieldReadFree(handle);
            gFieldMapStep++;
    case 9:
            FieldMapSetup();
            gFieldMapStep++;
            break;
    }
    if (gFieldMapStep == 10) {
        D_00239531 = 0;
        gFieldMapStep = 0;
        return 1;
    }
    return 0;
}
