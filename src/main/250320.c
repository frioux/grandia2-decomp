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
