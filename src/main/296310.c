/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern s32 D_003F9F40;
extern volatile s32 D_003F9F50;
extern volatile s32 D_003F9F54;
extern volatile s32 D_003F9F58;
extern s32 D_003F9F78;
extern s32 D_01147500[];
extern sceSifClientData D_01147970;
extern s32 D_01147A20;
void _sceCdSemaInit(void);
s32 func_00295E48(s32);
void printf(const char *, ...);
void sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void sceSifWriteBackDCache(void *, s32);
void SignalSema(s32);
s32 PollSema(s32);
extern char D_00400438[];
extern char D_00400448[];
extern char D_00400468[];

s32 sceCdDiskReady(s32 arg0) {
    s32 i;
    s32 *buf;

    if (D_003F9F40 > 0) {
        printf(D_00400438);
    }
    _sceCdSemaInit();
    if (D_003F9F54 != PollSema(D_003F9F54)) {
        return 6;
    }
    if (func_00295E48(1) != 0) {
        SignalSema(D_003F9F54);
        return (arg0 != 8) ? 6 : -1;
    }
    do {
        sceSifInitRpc(0);
        i = D_003F9F78;
    } while (0);
    if (i < 0) {
        while (1) {
            if (sceSifBindRpc(&D_01147970, 0x8000059A, 0) < 0) {
                if (D_003F9F40 > 0) {
                    printf(D_00400448);
                }
                for (i = 0x100000; i != -1; i--) {
                }
                continue;
            }
            if (D_01147970.serve != 0) {
                break;
            }
            for (i = 0x100000; i != -1; i--) {
            }
        }
        D_003F9F78 = 0;
    }
    D_01147A20 = arg0;
    sceSifWriteBackDCache(&D_01147A20, 4);
    buf = D_01147500;
    if (sceSifCallRpc(&D_01147970, 0, 0, &D_01147A20, 4, buf, 4, NULL, NULL) < 0) {
        SignalSema(D_003F9F54);
        return (arg0 != 8) ? 6 : -1;
    }
    if (D_003F9F40 > 0) {
        printf(D_00400468);
    }
    SignalSema(D_003F9F54);
    return *(s32 *)UNCACHED(buf);
}
