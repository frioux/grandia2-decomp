#include "common.h"
#include "slots.h"

typedef struct {
    u8 id[0x15];
} Table;

extern Table gMenuFileIdTable; /* which file each value of `which` loads */
extern u8 *gSaveMenuSetPtr;
extern u8 gMenuLoadedSet;
extern s8 gMenuLoadStep;
extern s32 gFieldMenuDir;
extern u8 *gSaveData;
extern void *gMsgFaceData;
extern s32 gMenuReadRequests;

void FieldHeapFree(void *p);
void *FieldHeapAlloc(s32 size);
void *FieldReadData(s32 read);
s32 FieldReadFree(s32 read);
s32 FieldReadSectors(s32 read);
u8 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
s32 FieldReadState(s32 read);
void MenuFreeTextures(s32);
void MenuLoadFaceTextures(s32);

/* Loads and builds the menu's resources for `which` over several frames,
 * returning 1 when there is nothing left to do. */
s32 MenuLoadResources(u8 which) {
    u8 unused[0x570];
    Table table = gMenuFileIdTable;
    s32 i;
    s32 read;

    switch (gMenuLoadStep) {
    case 0:
        gdFsSetDir(gFieldMenuDir);
        if (gMenuLoadedSet == 0) {
            gMenuLoadedSet = 1;
            *gSaveMenuSetPtr = 1;
            which = 1;
        } else if ((gSaveData[0x53E] & 0xF) == 2) {
            gMenuLoadedSet = which;
        } else if (gMenuLoadedSet != which) {
            gMenuLoadedSet = which;
        } else {
            return 1;
        }
        MenuFreeTextures(4);
        i = 0;
        while (which != table.id[i]) {
            i++;
        }
        read = FieldReadStart(0xA2, i, FieldHeapAlloc);
        gMenuReadRequests = read;
        gMenuLoadStep++;
        break;
    case 1:
        read = gMenuReadRequests;
        if (FieldReadState(read) == 2) {
            s32 sectors = FieldReadSectors(read);
            void *data = FieldReadData(read);

            njMemCopy32(gMsgFaceData, data, (sectors << 11) >> 5);
            FieldHeapFree(data);
            FieldReadFree(read);
            gMenuLoadStep++;
        }
        break;
    case 2:
        if (which != 0x63) {
            MenuLoadFaceTextures(0);
        } else {
            MenuLoadFaceTextures(2);
        }
        gMenuLoadStep++;
        break;
    }
    if (gMenuLoadStep == 3) {
        gMenuLoadStep = 0;
        return 1;
    }
    return 0;
}
