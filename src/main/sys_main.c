/*
 * The boot and the main loop: the tables the overlays call through, overlay
 * loading, the start-up of sound, video and pads, and the logo.
 */
#include "system.h"

/* the tables copied to 0x100000 and up, through which the overlays call us */
extern s32 slotTable100000[];
extern s32 slotTable100200[];
extern s32 slotTable100300[];
extern s32 slotTable100400[];
extern s32 slotTable101400[];
extern s32 slotTable101500[];
extern s32 slotTable101600[];
extern s32 slotTable101700[];
extern s32 slotTable101900[];
extern s32 slotTable102000[];
extern s32 slotTable102200[];
extern s32 slotTable103300[];
extern s32 slotTable103E00[];
extern s32 slotTable104000[];

typedef s32 (*ProgramEntry)(s32 argument, void *shared);

typedef struct {
    ProgramEntry entry; /* of the program in the record before */
    char *name;
    u8 *load;
} Program; /* size 0xC */

extern Program sysProgramTable[];
extern s32 sysProgramNumber;
extern u8 sysSharedParams[];

extern char D_003FA880[];
extern char D_003FA888[];
extern char D_003FA898[];
extern char D_003FA8B0[];
extern char D_003FA8B8[];
extern char D_003FA8C0[];
extern char D_003FA8D0[];
extern char D_003FA8E0[];
extern char D_003FA8E8[];

extern void *sysSoundBankHeader;
extern s32 sysDemoMode;
extern volatile s32 sysBootVsyncCount;

extern u8 vmsLcdShown[8];
extern s32 vmsLcdLastFrame;
extern char vmsLcdBootImage[];

extern u8 sysTexList[];
extern u8 sysTexName[];
extern u8 sysTexMem[];
extern void *sysTexBuffer;

extern void __main(void);
extern s32 printf(const char *format, ...);
extern void FlushCache(s32 mode);
extern void sysInitHardware(void);
extern void sysSystemInit(s32 mode, s32 frame, s32 count);
extern void sysSystemExit();
extern void sysIniReadSettings(void);
extern void checkSaveArea(void);
extern s32 SndDriverInit(void *params);
extern void syCfgInit(void *work);
extern void syCfgGetSoundMode(void *mode);
extern s32 syCfgExit(void);
extern void sdControl(s32 command, void *argument);
extern u32 syCblCheckCable(void);
extern void syBtExit();
extern void movReset(void);
extern void padRepeatInit();
extern void sysCheckVmsWarning();
extern void vmsLcdUpdate(void *images);
extern void njMemCopy32(s32 destination, void *source, s32 words);
extern void njSetAspect(f32 x, f32 y);
extern void njSetVSyncFunction(void (*function)(void));
extern void njPrintC(s32 position, char *text);
extern void njInitTexture(void *memory, s32 count);
extern void njInitTextureBuffer(void *buffer, s32 size);
extern void njSetTextureName(void *name, void *file, s32 index, s32 attributes);
extern void njLoadTexture(void *list);

void sysInputInit(void);
void sysBootVsyncHandler(void);

void sysInitSlotTables(void) {
    njMemCopy32(0x100000, slotTable100000, 0x10);
    njMemCopy32(0x100200, slotTable100200, 8);
    njMemCopy32(0x100300, slotTable100300, 8);
    njMemCopy32(0x100400, slotTable100400, 0x80);
    njMemCopy32(0x101400, slotTable101400, 8);
    njMemCopy32(0x101500, slotTable101500, 8);
    njMemCopy32(0x101600, slotTable101600, 8);
    njMemCopy32(0x101700, slotTable101700, 0x10);
    njMemCopy32(0x101900, slotTable101900, 8);
    njMemCopy32(0x102000, slotTable102000, 0x10);
    njMemCopy32(0x103300, slotTable103300, 0x58);
    njMemCopy32(0x102200, slotTable102200, 8);
    njMemCopy32(0x103E00, slotTable103E00, 0x10);
    njMemCopy32(0x104000, slotTable104000, 0x10);
}

/*
 * Reads overlay `number` from the disc to its load address and calls its entry
 * point, which is kept in the following record.  Returns what the overlay
 * returns: sysMain takes the next program's number from the low half.
 */
s32 LoadProgram(s32 number, s32 argument) {
    char *name = sysProgramTable[number].name;
    u8 *load = sysProgramTable[number].load;
    ProgramEntry *entry = &sysProgramTable[number + 1].entry;
    GdFsFile *file;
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
    load = (u8 *)*entry; /* the variable is reused, as the disc's registers are */
    FlushCache(0);
    FlushCache(2);
    printf(D_003FA898, load);
    return ((ProgramEntry)load)(argument, sysSharedParams);
}

typedef struct {
    void *bankHeader;
    void *bank;
    s32 bankSize;
    s32 unkC;
} SndDriverParams;

/* Loads the two sound driver files, starts the driver and sets mono or stereo
 * as the console is set. */
s32 sysSoundInit(void) {
    struct {
        SndDriverParams params;
        u8 cfgWork[0x4000];
        s32 stereo;
        u8 pad[0xC];
        s32 sectors;
        s32 mode;
    } s;
    GdFsFile *file;
    void *bank;

    file = sysFileOpen(D_003FA8B0, 0);
    if (file == 0) {
        return -1;
    }
    gdFsGetFileSctSize(file, &s.sectors);
    sysSoundBankHeader = memAlloc(s.sectors << 11);
    sysFileRead(file, s.sectors, sysSoundBankHeader);
    gdFsClose(file);
    file = sysFileOpen(D_003FA8B8, 0);
    if (file == 0) {
        return -1;
    }
    gdFsGetFileSctSize(file, &s.sectors);
    bank = memAlloc(s.sectors << 11);
    sysFileRead(file, s.sectors, bank);
    gdFsClose(file);
    s.params.bankHeader = sysSoundBankHeader;
    s.params.bank = bank;
    s.params.bankSize = s.sectors << 11;
    if (SndDriverInit(&s.params) < 0) {
        return -1;
    }
    syCfgInit(s.cfgWork);
    syCfgGetSoundMode(&s.mode);
    syCfgExit();
    if (s.mode == 0) {
        s.stereo = 0;
    } else {
        s.stereo = 1;
    }
    sdControl(0x100, &s.stereo);
    return 0;
}

/* Chooses the video mode for the cable, starts the system and the sound and
 * waits six fields. */
void sysUserInit(void) {
    f32 aspect;
    s32 mode;
    s32 i;
    u8 *shown;

    shown = vmsLcdShown;
    shown += 7;
    for (i = 0; i < 8; i++) {
        *shown-- = 0;
    }
    sysDemoMode = 0;
    vmsLcdLastFrame = -1;
    switch (syCblCheckCable()) {
    case 0:
        aspect = 0.5f;
        mode = 1;
        break;
    case 2:
        aspect = 0.45f;
        mode = 0x30;
        break;
    case 3:
        aspect = 0.45f;
        mode = 0x10030;
        break;
    default:
        aspect = 0.45f;
        mode = 0x10030;
        break;
    }
    sysSystemInit(mode, 0, 1);
    movReset();
    njSetAspect(1.0f, aspect);
    njSetVSyncFunction(sysBootVsyncHandler);
    sysSoundInit();
    sysBootVsyncCount = 0;
    while (sysBootVsyncCount < 6) {
    }
    njSetVSyncFunction(0);
}

void sysUserExit(void) {
    sysSystemExit();
    syBtExit();
}

/* Runs one program after another; each says which is next. */
void sysMain(void) {
    u32 argument = 0;

    __main();
    sysInitHardware();
    printf(D_003FA8C0);
    sysUserInit();
    sysInitSlotTables();
    sysIniReadSettings();
    sysInputInit();
    checkSaveArea();
    while (sysProgramNumber < 0x10) {
        argument = LoadProgram(sysProgramNumber, argument);
        sysProgramNumber = argument & 0xFFFF;
        argument >>= 16;
        if (argument == 0xFFFF) {
            njPrintC(0x20002, D_003FA8D0);
            break;
        }
    }
    sysUserExit();
}

void sysInputInit(void) {
    padRepeatInit();
    sysCheckVmsWarning();
}

void sysLoadLogoTexture(void) {
    njInitTexture(sysTexMem, 1);
    sysTexBuffer = memAlloc(0x20800);
    njInitTextureBuffer(sysTexBuffer, 0x20000);
    sysChangeDir(D_003FA8E0);
    njSetTextureName(sysTexName, D_003FA8E8, 0, 0x800000);
    njLoadTexture(sysTexList);
    memFree(sysTexBuffer);
}

void vmsLcdUpdateBoot(void) {
    vmsLcdUpdate(vmsLcdBootImage);
}

void sysDiscErrorStub(void) {
}

void sysBootVsyncHandler(void) {
    sysBootVsyncCount++;
}
