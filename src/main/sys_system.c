/* Bringing the machine's libraries up and down, and SYSTEM.INI. */
#include "system.h"

extern s32 sysDebugMode;
extern s32 sysDemoMode;
extern s32 sysProgramNumber;
extern s32 sysVmsWarningEnabled;
extern s32 sysIniLoadProgram;
extern s32 pdPeripheralWork;
extern s32 pdPeripheralWork2;
extern s32 sysCacheWorkRaw;
extern s32 sysStackWorkRaw;
extern s32 D_002E6E70;

extern s32 gdFsInit(s32 count, s32 work, s32 entries, s32 directory);
extern void gdFsFinish();
extern void njInitSystem(s32 mode, s32 frame, s32 count);
extern void njExitSystem();
extern void pdInitPeripheral(s32, s32 *, s32 *);
extern void pdExitPeripheral();
extern void syHwInit();
extern void syHwInit2();
extern void syHwFinish();
extern void syMallocInit(s32, s32, s32);
extern void syMallocFinish();
extern void syRtcInit();
extern void syRtcFinish();
extern void sySetImask(s32 mask);
extern char *strstr(const char *, const char *);
extern s32 sscanf(const char *, const char *, ...);

s32 sysIniReadLine(const char *source, char *line, s32 *position);

void sysSystemInit(s32 mode, s32 frame, s32 count) {
    /* matching quirk: the two buffer addresses have to be held in variables */
    int directory;
    int work;
    sySetImask(0xF);
    syHwInit();
    syMallocInit(0x8C400020, ((D_002E6E70 & 0xE0000000) | 0x0CFF0000) + 0x73BFFFE0, 0x0CFF0000);
    njInitSystem(mode, frame, count);
    syHwInit2();
    pdInitPeripheral(0, &pdPeripheralWork, &pdPeripheralWork2);
    syRtcInit();
    sySetImask(0);
    work = (((s32) (&sysCacheWorkRaw)) & 0xFFFFFFE0) + 0x20;
    directory = ((s32) (&sysStackWorkRaw)) & 0xFFFFFFE0;
    do {
    }
    while (gdFsInit(0x10, work, 0x800, directory + 0x20) != 0);
}

void sysSystemExit(void) {
    gdFsFinish();
    syRtcFinish();
    pdExitPeripheral();
    njExitSystem();
    syMallocFinish();
    syHwFinish();
    sySetImask(0xF);
}

/* Read the settings of the game's own section of the configuration file. */
void sysIniReadSettings(void) {
    char line[0x100];
    s32 size;
    s32 pos;
    s32 ours = 0;
    s32 sectors;
    void *file;
    char *text;

    sysChangeDir(STR_003FA998);
    file = gdFsOpen(STR_003FA9A0, 0);
    if (file == 0) {
        return;
    }
    gdFsGetFileSize(file, &size);
    sectors = (size + 0x7FF) >> 11;
    text = memAlloc(sectors << 11);
    sysFileRead(file, sectors, text);
    gdFsClose(file);
    text[size] = 0;
    pos = 0;
    while (sysIniReadLine(text, line, &pos) != -1) {
        if (line[0] == '[') {
            ours = 0;
        }
        if (strstr(line, STR_003FA9B0) != 0) {
            ours = 1;
        } else if (ours != 0) {
            if (strstr(line, STR_003FA9C0) != 0) {
                sscanf(line, STR_003FA9D0, &sysProgramNumber);
            } else if (strstr(line, STR_003FA9E8) != 0) {
                sscanf(line, STR_003FA9F8, &sysIniLoadProgram);
            } else if (strstr(line, STR_003FAA10) != 0) {
                sscanf(line, STR_003FAA20, &sysDebugMode);
            } else if (strstr(line, STR_003FAA30) != 0) {
                sscanf(line, STR_003FAA40, &sysVmsWarningEnabled);
            } else if (strstr(line, STR_003FAA50) != 0) {
                sscanf(line, STR_003FAA58, &sysDemoMode);
            }
        }
    }
    memFree(text);
}

/* Copies the next line of the text into line; -1 at its end. */
s32 sysIniReadLine(const char *source, char *line, s32 *position) {
    s32 result = 0;
    s32 i = 0;

    if (source[*position] == 0) {
        result = -1;
        goto end;
    }
    do { /* the wrapper is needed to match */
    loop:
        if (source[*position] == '\r') {
            if (source[++(*position)] == '\n') {
                ++(*position);
            }
            goto end;
        }
        line[i] = source[*position];
        ++(*position);
        i++;
        if (source[*position] != 0) {
            goto loop;
        }
        result = (i != 0) ? 0 : -1;
    } while (0); /* the loop form is what gets the disc's branch layout */
end:
    line[i] = 0;
    return result;
}
