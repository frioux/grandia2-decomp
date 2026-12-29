/* Waiting for the IOP. */
#include "common.h"

void iopBusyWait(void) {
    s32 var_v0;

    var_v0 = 0x270F;
    do {
        var_v0 -= 1;
    } while (var_v0 >= 0);
}

/* G: 8 */

typedef struct  {
    s32 lsn;
    s32 size;
    s32 pad[2];
} FsInfo;
typedef struct  {
    u8 pad0[0x50];
    s32 ready;
} Driver;
typedef struct  {
    volatile s32 index;
    s32 text;
} Header;
typedef struct {
    f32 a;
    f32 b;
    f32 c;
} Fade;
extern volatile f32 D_00401700;
extern volatile f32 D_00401704;
extern s32 sdSoundTable;
extern Driver *sndIopStatus;
extern char D_004018C0[];
extern char D_004018C8[];
extern char D_004018D0[];
extern s32 D_004018F0;
extern s32 D_004018F4;
extern s32 D_004018F8;
extern s32 sndInitDone;
extern s32 sdStzSector;
extern s32 sndLastVblank;
extern s32 sndVolumeCurve[];
extern s32 sndFadeInStep[];
extern s32 sndFadeOutRate[];
extern char D_003F4EB8[];
extern char D_003F4EE8[];
extern f32 sndListenerPos[];
extern Fade sndListenerDir;
extern u32 sdStzIndex[];

s32 iopCommand(s32, s32, s32, s32);
void iopDelay(void);
void iopUpdate(void);
f32 powf(f32, f32);
char *SndIniReadLine(char *, char *);
s32 sscanf(const char *, const char *, ...);
char *strcpy(char *, const char *);
s32 fsFind(char *, FsInfo *);
s32 fsReadFile(char *, void *);
void SndPcmMonitorOff(void);
s32 vblankCount(void);

s32 SndDriverInit(Header *header) {
    FsInfo info;
    char line[0x80];
    s32 value[2];
    char *p;
    s32 i;
    s32 a;
    s32 b;
    s32 c;
    f32 k;
    a = 10000;
    b = 10000;
    c = 9900;
    iopCommand(0x200, 0, 0, 0);
    k = D_00401700;
    sdSoundTable = header->index;
    iopUpdate();
    for (i = 0; i < 0x100; i++) {
        sndVolumeCurve[i] = ((s32) (powf(D_00401704, (f32) i) * k)) - 57;
        b = (b * 9800) / 10000;
        sndFadeOutRate[i] = 10000 - c;
        sndFadeInStep[i] = a;
        a = 10000 / (i + 1);
        c = (b * 9850) / 10000;
    }
    do {
        iopDelay();
        iopUpdate();
    }
    while (sndIopStatus->ready == 0);
    p = SndIniReadLine(line, (char *) header->text);
    sscanf(line, D_004018C0, &D_004018F0);
    p = SndIniReadLine(line, p);
    sscanf(line, D_004018C0, &D_004018F4);
    p = SndIniReadLine(line, p);
    sscanf(line, D_004018C0, &D_004018F8);
    for (i = 0; i < D_004018F0; i++) {
        p = SndIniReadLine(line, p);
        sscanf(line + 2, D_004018C8, value);
        iopCommand(0x202, i, value[0], 0);
    }
    iopUpdate();
    iopDelay();
    for (i = 0; i < D_004018F4; i++) {
        p = SndIniReadLine(line, p);
        sscanf(line + 2, D_004018D0, &value[0], &value[1]);
        iopCommand(0x204, i, value[0], value[1]);
    }
    p = SndIniReadLine(line, p);
    strcpy(D_003F4EE8, line);
    p = SndIniReadLine(line, p);
    strcpy(D_003F4EB8, line);
    if ((fsReadFile(D_003F4EE8, sdStzIndex) < 0) || (fsFind(D_003F4EB8, &info) < 0)) {
        return -1;
    }
    sndListenerPos[1] = 0.0f;
    sndListenerPos[0] = 0.0f;
    sdStzSector = info.lsn;
    sndListenerPos[2] = 0.0f;
    sndListenerDir.b = 0.0f;
    sndListenerDir.a = 0.0f;
    sndListenerDir.c = 1.0f;
    SndPcmMonitorOff();
    sndInitDone = 1;
    sndLastVblank = vblankCount();
    return 0;
}
