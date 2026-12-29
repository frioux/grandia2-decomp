#include "common.h"

extern void njMemCopy32(s32, s32 *, s32);
extern s32 D_003E9A00;
extern s32 D_003E9B28;
extern s32 D_003E9BD4;
extern s32 D_003E9C88;
extern s32 D_003EA348;
extern s32 D_003EA434;
extern s32 D_003EA530;
extern s32 D_003EA5F4;
extern s32 D_003EA6C4;
extern s32 D_003EA820;
extern s32 D_003EA920;
extern s32 D_003EA9E0;
extern s32 D_003EAA40;
extern s32 D_003EAA60;

void sysInitSlotTables(void) {
    njMemCopy32(0x100000, &D_003E9A00, 0x10);
    njMemCopy32(0x100200, &D_003E9B28, 8);
    njMemCopy32(0x100300, &D_003E9BD4, 8);
    njMemCopy32(0x100400, &D_003E9C88, 0x80);
    njMemCopy32(0x101400, &D_003EA348, 8);
    njMemCopy32(0x101500, &D_003EA434, 8);
    njMemCopy32(0x101600, &D_003EA530, 8);
    njMemCopy32(0x101700, &D_003EA6C4, 0x10);
    njMemCopy32(0x101900, &D_003EA5F4, 8);
    njMemCopy32(0x102000, &D_003EA820, 0x10);
    njMemCopy32(0x103300, &D_003EA920, 0x58);
    njMemCopy32(0x102200, &D_003EA9E0, 8);
    njMemCopy32(0x103E00, &D_003EAA60, 0x10);
    njMemCopy32(0x104000, &D_003EAA40, 0x10);
}

typedef s32 (*Entry)(s32 argument, void *context);
typedef struct {
    Entry entry; /* of the program before */
    char *name;
    u8 *load;
} Program; /* size 0xC */
extern Program sysProgramTable[];
extern u8 sysSharedParams[];
extern char D_003FA880[];
extern char D_003FA888[];
extern char D_003FA898[];
extern void sysChangeDir(char *directory);
extern void *sysFileOpen(char *name, s32 mode);
extern void gdFsGetFileSize(void *file, s32 *size);
extern void sysFileRead(void *file, s32 sectors, u8 *destination);
extern void gdFsClose(void *file);
extern s32 printf(const char *format, ...);
extern void FlushCache(s32 mode);

/*
 * Reads overlay `number` from the disc to its load address and calls its entry
 * point, which is kept in the following record.  Returns what the overlay
 * returns: main() takes the next program's number from the low half.
 */
s32 LoadProgram(s32 number, s32 argument) {
    char *name = sysProgramTable[number].name;
    u8 *load = sysProgramTable[number].load;
    Entry *slot = &sysProgramTable[number + 1].entry;
    void *file;
    s32 size;

    sysChangeDir(D_003FA880);
    printf(D_003FA888, name);
    file = sysFileOpen(name, 0);
    if (file == 0) {
        return 0;
    }
    gdFsGetFileSize(file, &size);
    sysFileRead(file, (size + 0x7FF) >> 11, load);
    gdFsClose(file);
    load = (u8 *)*slot; /* the variable is reused, as the disc's registers are */
    FlushCache(0);
    FlushCache(2);
    printf(D_003FA898, load);
    return ((Entry)load)(argument, sysSharedParams);
}
