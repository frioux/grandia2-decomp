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
extern s8 gMenuResourceReadStep;
extern s32 gMenuFileBuffer;
extern s32 gMenuFilePartition;
extern s32 gMenuFileBufferUsed;
extern s32 gMenuResourceReads[11];
extern s32 gFieldMenuDir;
extern s32 gMsgFaceData;
extern void *gSaveData;
extern void *gMembers[];
extern s32 gFontCharCount;
extern void *gMemberStartTable;
extern void *gMemberLevelTable;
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
    switch (gMenuResourceReadStep) {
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
            gMenuResourceReadStep++;
            break;
        case 1:
            gMenuResourceReads[0] = FieldReadStart(0xA0, 0, FieldHeapAlloc);
            gMenuResourceReads[1] = FieldReadStart(0xA0, 1, FieldHeapAlloc);
            gMenuResourceReads[2] = FieldReadStart(0xA0, 2, FieldHeapAlloc);
            gMenuResourceReads[3] = FieldReadStart(0xA0, 3, FieldHeapAlloc);
            gMenuResourceReads[4] = FieldReadStart(0xA0, 4, FieldHeapAlloc);
            gMenuResourceReads[5] = FieldReadStart(0xA0, 5, FieldHeapAlloc);
            gMenuResourceReads[6] = FieldReadStart(0xA0, 6, FieldHeapAlloc);
            gMenuResourceReads[7] = FieldReadStart(0xA0, 7, FieldHeapAlloc);
            gMenuResourceReads[8] = FieldReadStart(0xA0, 8, FieldHeapAlloc);
            gMenuResourceReads[9] = FieldReadStart(0xA0, 9, FieldHeapAlloc);
            gMenuResourceReads[10] = FieldReadStart(0xA0, 10, FieldHeapAlloc);
            gMenuResourceReadStep++;
            break;
        case 2:
            read = gMenuResourceReads[gMenuResourceReadStep - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gMemberStartTable = buffer;
                FieldReadFree(read);
                gMenuResourceReadStep++;
            }
            break;
        case 3:
            read = gMenuResourceReads[gMenuResourceReadStep - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gMemberLevelTable = buffer;
                FieldReadFree(read);
                gMenuResourceReadStep++;
            }
            break;
        case 4:
            read = gMenuResourceReads[gMenuResourceReadStep - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gSkillBookTable = buffer;
                FieldReadFree(read);
                gMenuResourceReadStep++;
            }
            break;
        case 5:
            read = gMenuResourceReads[gMenuResourceReadStep - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gMemberSkillTable = buffer;
                FieldReadFree(read);
                gMenuResourceReadStep++;
            }
            break;
        case 6:
            read = gMenuResourceReads[gMenuResourceReadStep - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gSkillTable = buffer;
                FieldReadFree(read);
                gMenuResourceReadStep++;
            }
            break;
        case 7:
            read = gMenuResourceReads[gMenuResourceReadStep - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gSetSkillBookTable = buffer;
                FieldReadFree(read);
                gMenuResourceReadStep++;
            }
            break;
        case 8:
            read = gMenuResourceReads[gMenuResourceReadStep - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gSetSkillTable = buffer;
                FieldReadFree(read);
                gMenuResourceReadStep++;
            }
            break;
        case 9:
            {
                s32 state = FieldReadState(gMenuResourceReads[gMenuResourceReadStep - 2]);

                if (state == 2) {
                    read = gMenuResourceReads[gMenuResourceReadStep - 2];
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
                        gMenuResourceReadStep++;
                    }
                }
            }
            break;
        case 10:
            read = gMenuResourceReads[gMenuResourceReadStep - 2];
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
                gMenuResourceReadStep++;
            }
            break;
        case 11:
            read = gMenuResourceReads[gMenuResourceReadStep - 2];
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
                gMenuResourceReadStep++;
            }
            break;
        case 12:
            read = gMenuResourceReads[gMenuResourceReadStep - 2];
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
                gMenuResourceReadStep++;
            }
            break;
    }
    if (gMenuResourceReadStep == 0xD) {
        gMenuResourceReadStep = 0;
        return 1;
    }
    return 0;
}
