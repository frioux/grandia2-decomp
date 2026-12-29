#include "common.h"

extern s32 sysFileOpen(const char *, s32);
extern void gdFsGetFileSctSize(s32, void *);
extern void *memAlloc(s32);
extern void sysFileRead(s32, s32, void *);
extern void gdFsClose(s32);
extern s32 SndDriverInit(void *);
extern void syCfgInit(void *);
extern void syCfgGetSoundMode(void *);
extern s32 syCfgExit(void);
extern void sdControl(s32, void *);
extern char D_003FA8B0[];
extern char D_003FA8B8[];
extern void *sysSoundBankHeader;

typedef struct  {
    void *mem0;
    void *mem1;
    s32 size;
    s32 pad;
    u8 info[0x4000];
    s32 flag;
    u8 pad2[0xC];
    s32 sectors;
    s32 mode;
} S;

s32 sysSoundInit(void) {
    S s;
    s32 f;
    void *m;
    f = sysFileOpen(D_003FA8B0, 0);
    if (f == 0) {
        return -1;
    }
    gdFsGetFileSctSize(f, &s.sectors);
    sysSoundBankHeader = memAlloc(s.sectors << 11);
    sysFileRead(f, s.sectors, sysSoundBankHeader);
    gdFsClose(f);
    f = sysFileOpen(D_003FA8B8, 0);
    if (f == 0) {
        return -1;
    }
    gdFsGetFileSctSize(f, &s.sectors);
    m = memAlloc(s.sectors << 11);
    sysFileRead(f, s.sectors, m);
    gdFsClose(f);
    s.mem0 = sysSoundBankHeader;
    s.mem1 = m;
    s.size = s.sectors << 11;
    if (SndDriverInit(&s) < 0) {
        return -1;
    }
    syCfgInit(s.info);
    syCfgGetSoundMode(&s.mode);
    syCfgExit();
    if (s.mode == 0) {
        s.flag = 0;
    } else {
        s.flag = 1;
    }
    sdControl(0x100, &s.flag);
    return 0;
}

extern u8 vmsLcdShown[8];
extern s32 vmsLcdLastFrame;
extern s32 sysDemoMode;
extern volatile s32 sysBootVsyncCount;
extern u32 syCblCheckCable(void);
extern void sysSystemInit(s32, s32, s32);
extern void movReset(void);
extern void njSetAspect(f32, f32);
extern void njSetVSyncFunction(void (*)(void));
extern void sysBootVsyncHandler(void);

void sysUserInit(void) {
    f32 aspect;
    s32 mode;
    s32 i;
    u8 *p;
    p = vmsLcdShown;
    p += 7;
    for (i = 0; i < 8; i++) {
        *p-- = 0;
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
