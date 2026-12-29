#include "common.h"
#include "slots.h"

typedef struct {
    void *block;
    s32 size;
} HeapEntry;

typedef struct {
    s32 count;
    HeapEntry entries[1];
} HeapList;

extern HeapList gFieldHeapList;
extern s8 D_002378BC;
extern s32 gMenuFileBuffer;
extern s32 gMenuFilePartition;
extern s32 gMenuFileBufferUsed;
extern s32 D_00246A98[11];
extern s32 gFieldMenuDir;
extern s32 gMsgFaceData;
extern void *gSaveData;
extern void *gMembers[];
extern s32 gFontCharCount;
extern void *D_0023A35C;
extern void *D_0023A364;
extern void *gSkillBookTable;
extern void *gMemberSkillTable;
extern void *gSkillTable;
extern void *gSetSkillBookTable;
extern void *gSetSkillTable;
extern void *gItemTable;
extern void *gFontGlyphData;
extern void *gFontCharCodes;
extern void *gFontGlyphMargins;
extern void *FieldHeapAlloc(s32 size);
extern s32 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 read);
extern s32 FieldReadSectors(s32 read);
extern void *FieldReadData(s32 read);
extern s32 FieldReadFree(s32 read);
extern void FieldHeapFree(void *data);
extern void *FieldStaticAlloc32(s32 size);
extern s32 TextBuffersAlloc(void);
extern s32 MenuLoadPartition(char *name, s32 arg1);

s32 MenuLoadResourcesStep(void) {
    s32 read;
    void *data;
    void *buffer;
    s32 unused[8];
    switch (D_002378BC) {
        case 0:
            gMenuFileBuffer = (s32) FieldStaticAlloc32(0x118);
            gMenuFilePartition = 0xA0;
            gMenuFileBufferUsed = 0;
            TextBuffersAlloc();
            gMsgFaceData = (s32) FieldStaticAlloc32(0x49000);
            gSaveData = FieldStaticAlloc32(0x678);
            gMembers[0] = FieldStaticAlloc32(0x57C);
            (*(void (**)(s32 *, s32, s32))memsetSlot)(gSaveData, 0, 0x678);
            (*(void (**)(s32 *, s32, s32))memsetSlot)(gMembers[0], 0, 0x57C);
            gdFsSetDir(gFieldMenuDir);
            MenuLoadPartition(STR_00240E80, 0xB);
            MenuLoadPartition(STR_00240E90, 0xC);
            MenuLoadPartition(STR_00240EA0, 0x15);
            MenuLoadPartition(STR_00240EB0, 1);
            MenuLoadPartition(STR_00240EC0, 9);
            D_002378BC++;
            break;
        case 1:
            D_00246A98[0] = FieldReadStart(0xA0, 0, FieldHeapAlloc);
            D_00246A98[1] = FieldReadStart(0xA0, 1, FieldHeapAlloc);
            D_00246A98[2] = FieldReadStart(0xA0, 2, FieldHeapAlloc);
            D_00246A98[3] = FieldReadStart(0xA0, 3, FieldHeapAlloc);
            D_00246A98[4] = FieldReadStart(0xA0, 4, FieldHeapAlloc);
            D_00246A98[5] = FieldReadStart(0xA0, 5, FieldHeapAlloc);
            D_00246A98[6] = FieldReadStart(0xA0, 6, FieldHeapAlloc);
            D_00246A98[7] = FieldReadStart(0xA0, 7, FieldHeapAlloc);
            D_00246A98[8] = FieldReadStart(0xA0, 8, FieldHeapAlloc);
            D_00246A98[9] = FieldReadStart(0xA0, 9, FieldHeapAlloc);
            D_00246A98[10] = FieldReadStart(0xA0, 10, FieldHeapAlloc);
            D_002378BC++;
            break;
        case 2:
            read = D_00246A98[D_002378BC - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                D_0023A35C = buffer;
                FieldReadFree(read);
                D_002378BC++;
            }
            break;
        case 3:
            read = D_00246A98[D_002378BC - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                D_0023A364 = buffer;
                FieldReadFree(read);
                D_002378BC++;
            }
            break;
        case 4:
            read = D_00246A98[D_002378BC - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gSkillBookTable = buffer;
                FieldReadFree(read);
                D_002378BC++;
            }
            break;
        case 5:
            read = D_00246A98[D_002378BC - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gMemberSkillTable = buffer;
                FieldReadFree(read);
                D_002378BC++;
            }
            break;
        case 6:
            read = D_00246A98[D_002378BC - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gSkillTable = buffer;
                FieldReadFree(read);
                D_002378BC++;
            }
            break;
        case 7:
            read = D_00246A98[D_002378BC - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gSetSkillBookTable = buffer;
                FieldReadFree(read);
                D_002378BC++;
            }
            break;
        case 8:
            read = D_00246A98[D_002378BC - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gSetSkillTable = buffer;
                FieldReadFree(read);
                D_002378BC++;
            }
            break;
        case 9:
            {
                s32 state = FieldReadState(D_00246A98[D_002378BC - 2]);

                if (state == 2) {
                    read = D_00246A98[D_002378BC - 2];
                    state = FieldReadState(read);
                    if (state == 2) {
                        s32 size;

                        size = FieldReadSectors(read) << 11;
                        buffer = FieldStaticAlloc32(size);
                        data = FieldReadData(read);
                        (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                        FieldHeapFree(data);
                        gItemTable = buffer;
                        FieldReadFree(read);
                        D_002378BC++;
                    }
                }
            }
            break;
        case 10:
            read = D_00246A98[D_002378BC - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                (*(void (**)(s32 *, s32, s32))memsetSlot)(buffer, 0, size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gFontGlyphData = buffer;
                FieldReadFree(read);
                D_002378BC++;
            }
            break;
        case 11:
            read = D_00246A98[D_002378BC - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                (*(void (**)(s32 *, s32, s32))memsetSlot)(buffer, 0, size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gFontCharCodes = buffer;
                gFontCharCount = size;
                FieldReadFree(read);
                D_002378BC++;
            }
            break;
        case 12:
            read = D_00246A98[D_002378BC - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                (*(void (**)(s32 *, s32, s32))memsetSlot)(buffer, 0, size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gFontGlyphMargins = buffer;
                FieldReadFree(read);
                D_002378BC++;
            }
            break;
    }
    if (D_002378BC == 0xD) {
        D_002378BC = 0;
        return 1;
    }
    return 0;
}
