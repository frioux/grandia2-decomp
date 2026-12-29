#include "field_map.h"
#include "slots.h"

/* The map's files, one step of the load per call: docs/map-loading.md. The
archive is opened as AFS partition 0x81 and its entries are read in this
order: 0 (the data block), 5, 1, 2, 3, 4, 6. */

extern char gFieldArchiveName[];
extern u8 gFieldMapPartitionInfo[]; /* the partition's table of contents */
extern s32 gFieldMapReads[];
extern u32 gFieldCacheSwapSize;
extern u8 *gFieldCacheSwap;
extern u8 *gFieldMapData;
extern s32 gFieldChunkList;
extern s8 gFieldMapStep;
extern s8 D_00239531;
extern s32 gFieldMapWait;
extern s32 gFieldCacheState;
extern s32 gFieldCacheMap;
extern u8 *gFieldCache;
extern u8 *gFieldObjArenaFile;
extern u8 *gFieldTenantArenaFile;
extern u8 *gFieldTenantKeptFile;
extern u8 *gFieldObjKeptFile;
extern s32 gFieldMapVersion;
extern s32 gFieldObjArenaFileSize;
extern s32 gFieldObjKeptFileSize;
extern s32 gFieldTenantArenaFileSize;
extern s32 gFieldTenantKeptFileSize;
extern u32 gFieldCacheSize;
extern s32 gFieldTexFileSize;
extern s32 gFieldTimeOfDayFileSize;
extern s32 gFldBgFileSize;
extern s32 gFieldWorkBuffer;
extern void *gFieldMapDir;
extern s32 gFldModelPool;
extern s32 gFieldMapModelPool;
extern s32 gFieldMap;

extern char gFieldMapArchiveExt[]; /* the archive extension */
extern s32 FieldMapName(s32 map, char *out);
extern void FieldMapCacheSave(void);
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern u8 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 read);
extern void *FieldReadData(s32 read);
extern s32 FieldReadSectors(s32 read);
extern s32 FieldReadFree(s32 read);
extern void *FieldArenaAlloc(s32 size);
extern void FieldClearWords(void *dst, s32 size);
extern void TexChunksLoadFree(void *, s32);
extern void FileChunk8List(void *, s32, s32);
extern void FileChunkParse(void *, s32, s32);
extern void FieldMapPoolSetup(void *, s32);
extern void MdlPoolSelect(void *);
extern void FieldMapChunksSetup(s32);
extern void SndBankFlush(void *bank);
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
            (*(s32 (**)(char *, char *)) strcatSlot)(gFieldArchiveName, gFieldMapArchiveExt);
            (*(s32 (**)(void *)) gdFsSetDirSlot)(gFieldMapDir);
            if ((*(s32 (**)(s32, char *, u8 *, s32)) afsLoadPartitionSlot)(0x81, gFieldArchiveName, gFieldMapPartitionInfo, 9) != 0) {
                gFieldMapWait = 30;
                break;
            }
            gFieldMapWait = 0;
            gFieldMapStep++;
    case 1:
            gFieldMapReads[0] = FieldReadStart(0x81, 0, FieldHeapAlloc);
            gFieldMapReads[1] = FieldReadStart(0x81, 5, FieldHeapAlloc);
            if (!(gFieldCacheState & 1) || gFieldCacheMap != map) {
                FieldMapCacheSave();
                gFieldMapReads[2] = FieldReadStart(0x81, 1, FieldHeapAlloc);
            } else {
                sectors = ((gFieldObjArenaFileSize - 1) >> 11) + 1;
                gFieldCacheSwap = FieldHeapAlloc(sectors << 11);
                njMemCopySQ(gFieldCacheSwap, gFieldObjArenaFile, (sectors << 11) >> 5);
                gFieldCacheSwapSize = gFieldObjArenaFileSize;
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
                sysLzExpand(buffer, packed->data);
            } else {
                buffer = FieldArenaAlloc(sectors << 11);
                njMemCopySQ(buffer, data, (sectors << 11) >> 5);
            }
            FieldHeapFree(file);
            gFieldMapData = buffer;
            gFieldMapVersion = ((s32 *) buffer)[1];
            gFieldTexFileSize = ((s32 *) buffer)[0x100 / 4];
            gFieldObjArenaFileSize = ((s32 *) buffer)[0xF0 / 4];
            gFieldObjKeptFileSize = ((s32 *) buffer)[0xF4 / 4];
            gFieldTenantArenaFileSize = ((s32 *) buffer)[0xF8 / 4];
            gFieldTenantKeptFileSize = ((s32 *) buffer)[0xFC / 4];
            gFieldTimeOfDayFileSize = ((s32 *) buffer)[0x108 / 4];
            gFldBgFileSize = ((s32 *) buffer)[0x110 / 4];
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
                TexChunksLoadFree(extra, gFieldTexFileSize);
                FieldHeapFree(extra);
            }
            FieldReadFree(handle);
            gFieldMapStep++;
            break;
    case 4:
            if (gFieldCacheState != 0 && map == gFieldCacheMap) {
                buffer = FieldArenaAlloc(gFieldCacheSize);
                gFieldObjArenaFile = buffer;
                sectors = ((gFieldCacheSize - 1) >> 11) + 1;
                (*(void (**)(void *, void *, s32)) njMemCopySQSlot)(buffer, gFieldCache, (sectors << 11) >> 5);
                sectors = ((gFieldCacheSwapSize - 1) >> 11) + 1;
                (*(void (**)(void *, void *, s32)) njMemCopySQSlot)(gFieldCache, gFieldCacheSwap, (sectors << 11) >> 5);
                gFieldCacheSize = gFieldCacheSwapSize;
                FieldHeapFree(gFieldCacheSwap);
                gFieldChunkList = gFieldWorkBuffer;
                FileChunk8List(gFieldObjArenaFile, gFieldObjArenaFileSize, gFieldChunkList);
                FieldMapPoolSetup(&gFldModelPool, gFieldChunkList);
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
                    sysLzExpand(buffer, packed->data);
                } else {
                    buffer = FieldArenaAlloc(sectors << 11);
                    njMemCopySQ(buffer, data, (sectors << 11) >> 5);
                }
                FieldHeapFree(file);
                gFieldObjArenaFile = buffer;
                gFieldChunkList = gFieldWorkBuffer;
                FileChunkParse(buffer, gFieldObjArenaFileSize, gFieldChunkList);
                FieldMapPoolSetup(&gFldModelPool, gFieldChunkList);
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
                    sysLzExpand(buffer, packed->data);
                } else {
                    buffer = FieldArenaAlloc(sectors << 11);
                    njMemCopySQ(buffer, data, (sectors << 11) >> 5);
                }
                FieldHeapFree(file);
                gFieldTenantArenaFile = buffer;
                gFieldChunkList = gFieldWorkBuffer;
                FileChunkParse(buffer, gFieldTenantArenaFileSize, gFieldChunkList);
                FieldMapPoolSetup(&gFieldMapModelPool, gFieldChunkList);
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
                    sysLzExpand(buffer, packed->data);
                    FieldHeapFree(packed);
                }
                gFieldObjKeptFile = buffer;
                gFieldChunkList = gFieldWorkBuffer;
                FileChunkParse(buffer, gFieldObjKeptFileSize, gFieldChunkList);
                MdlPoolSelect(&gFldModelPool);
                FieldMapChunksSetup(gFieldChunkList);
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
                    sysLzExpand(buffer, packed->data);
                    FieldHeapFree(packed);
                }
                gFieldTenantKeptFile = buffer;
                gFieldChunkList = gFieldWorkBuffer;
                FileChunkParse(buffer, gFieldTenantKeptFileSize, gFieldChunkList);
                MdlPoolSelect(&gFieldMapModelPool);
                FieldMapChunksSetup(gFieldChunkList);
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
                SndBankFlush(extra);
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
