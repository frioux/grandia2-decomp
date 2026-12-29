#include "common.h"

extern void njMemCopy32(s32, s32 *, s32);
extern s32 slotTable100000;
extern s32 slotTable100200;
extern s32 slotTable100300;
extern s32 slotTable100400;
extern s32 slotTable101400;
extern s32 slotTable101500;
extern s32 slotTable101600;
extern s32 slotTable101900;
extern s32 slotTable101700;
extern s32 slotTable102000;
extern s32 slotTable103300;
extern s32 slotTable102200;
extern s32 slotTable104000;
extern s32 slotTable103E00;

void sysInitSlotTables(void) {
    njMemCopy32(0x100000, &slotTable100000, 0x10);
    njMemCopy32(0x100200, &slotTable100200, 8);
    njMemCopy32(0x100300, &slotTable100300, 8);
    njMemCopy32(0x100400, &slotTable100400, 0x80);
    njMemCopy32(0x101400, &slotTable101400, 8);
    njMemCopy32(0x101500, &slotTable101500, 8);
    njMemCopy32(0x101600, &slotTable101600, 8);
    njMemCopy32(0x101700, &slotTable101700, 0x10);
    njMemCopy32(0x101900, &slotTable101900, 8);
    njMemCopy32(0x102000, &slotTable102000, 0x10);
    njMemCopy32(0x103300, &slotTable103300, 0x58);
    njMemCopy32(0x102200, &slotTable102200, 8);
    njMemCopy32(0x103E00, &slotTable103E00, 0x10);
    njMemCopy32(0x104000, &slotTable104000, 0x10);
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
