/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    u32 lsn;
    u32 size;
    char name[16];
    u8 date[8];
} sceCdlFILE;
typedef struct {
    sceCdlFILE file;
    char name[256];
    void *addr;
} SearchFileBuf;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern s32 D_003F9F40;
extern s32 D_003F9F48;
extern volatile s32 D_003F9F50;
extern volatile s32 D_003F9F54;
extern volatile s32 D_003F9F58;
extern s32 D_003F9F68;
extern s32 D_011464C0;
extern u8 D_011464C8[];
extern SearchFileBuf D_01146640;
extern s32 D_01146780[];
extern sceSifClientData D_011467E8;
s32 _sceCdSemaInit(void);
s32 func_00295DA8(s32);
s32 printf(const char *, ...);
void *memcpy(void *, const void *, u32);
s32 sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 sceSifWriteBackDCache(void *, s32);
s32 ReferThreadStatus(s32, void *);
s32 SignalSema(s32);
s32 PollSema(s32);
extern char D_00400258[];
extern char D_00400278[];
extern char D_00400290[];
extern char D_004002A0[];
extern char D_004002B0[];

s32 sceCdSearchFile(sceCdlFILE *fp, const char *name) {
    s32 i;
    s32 ret;
    s32 j;

    _sceCdSemaInit();
    if (D_003F9F50 != PollSema(D_003F9F50)) {
        return 0;
    }
    D_003F9F48 = 1;
    ReferThreadStatus(D_011464C0, D_011464C8);
    if (func_00295DA8(1) != 0) {
        goto fail;
    }
    do {
        sceSifInitRpc(0);
        j = D_003F9F68;
    } while (0);
    if (j < 0) {
        while (1) {
            if (sceSifBindRpc(&D_011467E8, 0x80000597, 0) < 0) {
                if (D_003F9F40 > 0) {
                    printf(D_00400258);
                }
                for (j = 0x100000; j != -1; j--) {
                }
                continue;
            }
            if (D_011467E8.serve != 0) {
                break;
            }
            for (j = 0x100000; j != -1; j--) {
            }
        }
        D_003F9F68 = 0;
    }
    for (i = 0; i < 256; i++) {
        if ((D_01146640.name[i] = name[i]) == 0) {
            break;
        }
    }
    if (i == 256) {
        D_01146640.name[255] = 0;
    }
    D_01146640.addr = &D_01146640;
    if (D_003F9F40 > 0) {
        printf(D_00400278, D_01146640.name);
    }
    sceSifWriteBackDCache(&D_01146640, sizeof(SearchFileBuf));
    if (sceSifCallRpc(&D_011467E8, 0, 0, &D_01146640, sizeof(SearchFileBuf), D_01146780, 4, NULL, NULL) < 0) {
    fail:
        SignalSema(D_003F9F50);
        return 0;
    }
    memcpy(fp, (void *)UNCACHED(&D_01146640), sizeof(sceCdlFILE));
    if (D_003F9F40 > 0) {
        printf(D_00400290, fp->name);
    }
    if (D_003F9F40 > 0) {
        printf(D_004002A0, fp->size);
    }
    do {
        if (D_003F9F40 > 0) {
            printf(D_004002B0, fp->lsn);
        }
        ret = *(s32 *)UNCACHED(D_01146780);
        SignalSema(D_003F9F50);
    } while (0);
    return ret;
}
