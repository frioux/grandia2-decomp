#include "common.h"

extern void gdFsFinish();
extern void pdExitPeripheral();
extern void syHwFinish();
extern void syMallocFinish();
extern void syRtcFinish();
extern void sySetImask(s32);
extern void njExitSystem();

void sysSystemExit(void) {
    gdFsFinish();
    syRtcFinish();
    pdExitPeripheral();
    njExitSystem();
    syMallocFinish();
    syHwFinish();
    sySetImask(0xF);
}

extern s32 sysDebugMode;
extern s32 sysDemoMode;
extern s32 sysProgramNumber;
extern s32 sysVmsWarningEnabled;
extern s32 sysIniLoadProgram;
extern void sysChangeDir(const char *);
extern void *gdFsOpen(const char *, s32);
extern void gdFsGetFileSize(void *, s32 *);
extern void sysFileRead(void *, s32, void *);
extern void gdFsClose(void *);
extern s32 sysIniReadLine(const char *, char *, s32 *);
extern void *memAlloc(s32);
extern void memFree(void *);
extern char *strstr(const char *, const char *);
extern s32 sscanf(const char *, const char *, ...);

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
