#include "common.h"
#include "field_map.h"
#include "slots.h"

extern s32 gFieldKeptFilesStep;
extern s32 D_00239524;
extern s32 gFieldMapReads[];
extern u8 *gFieldTenantKeptFile;
extern u8 *gFieldObjKeptFile;
extern s32 gFieldTenantKeptFileSize;
extern s32 gFieldObjKeptFileSize;
extern s32 gFieldWorkBuffer;
extern s32 gFieldChunkList;
extern s32 gFldModelPool;
extern s32 gFieldMapModelPool;
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern u8 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 read);
extern void *FieldReadData(s32 read);
extern s32 FieldReadSectors(s32 read);
extern s32 FieldReadFree(s32 read);
extern void FileChunkParse(void *, s32, s32);
extern void MdlPoolSelect(void *);

s32 FieldMapKeptTablesLoad(s32);

/* Loads the two files of a map's second area, one step a call. */
s32 FieldMapKeptFilesLoad(void) {
    s32 handle;
    s32 sectors;
    u8 *buffer;
    PackedFile *packed;

    switch (gFieldKeptFilesStep) {
    case 0:
        gFieldMapReads[4] = FieldReadStart(0x81, 3, FieldHeapAlloc);
        gFieldMapReads[5] = FieldReadStart(0x81, 4, FieldHeapAlloc);
        gFieldKeptFilesStep++;
        break;
    case 1:
        handle = gFieldMapReads[4];
        if (FieldReadState(handle) != 2) {
            break;
        }
        sectors = FieldReadSectors(handle);
        gFieldObjKeptFile = 0;
        if (sectors != 0) {
            buffer = FieldReadData(handle);
            packed = (PackedFile *)buffer;
            if (packed->magic == PACKED_MAGIC) {
                sectors = ((packed->size - 1) >> 11) + 1;
                buffer = FieldHeapAlloc(sectors << 11);
                sysLzExpand(buffer, packed->data);
                FieldHeapFree(packed);
            }
            gFieldObjKeptFile = buffer;
            gFieldChunkList = gFieldWorkBuffer;
            FileChunkParse(buffer, gFieldObjKeptFileSize, gFieldChunkList);
            MdlPoolSelect(&gFldModelPool);
        }
        FieldReadFree(handle);
        gFieldKeptFilesStep++;
    case 2:
        handle = gFieldMapReads[5];
        if (FieldReadState(handle) != 2) {
            break;
        }
        sectors = FieldReadSectors(handle);
        gFieldTenantKeptFile = 0;
        if (sectors != 0) {
            buffer = FieldReadData(handle);
            packed = (PackedFile *)buffer;
            if (packed->magic == PACKED_MAGIC) {
                sectors = ((packed->size - 1) >> 11) + 1;
                buffer = FieldHeapAlloc(sectors << 11);
                sysLzExpand(buffer, packed->data);
                FieldHeapFree(packed);
            }
            gFieldTenantKeptFile = buffer;
            gFieldChunkList = gFieldWorkBuffer;
            FileChunkParse(buffer, gFieldTenantKeptFileSize, gFieldChunkList);
            MdlPoolSelect(&gFieldMapModelPool);
        }
        FieldReadFree(handle);
        gFieldKeptFilesStep = 0;
        if (D_00239524 != 0) {
            FieldMapKeptTablesLoad(D_00239524);
        }
        return 1;
    }
    return 0;
}
