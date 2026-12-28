/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 60 */
#include "common.h"

/* volatile in delay slots */

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    u16 cmd;
    u16 size;
    u8 data[0x80];
} NCmdBuf;

extern s32 D_003F9F40;
extern s32 D_003F9F48;
extern s32 D_003F9F50;
extern s32 D_003F9F6C;
extern s32 D_01146540[];
extern sceSifClientData D_011467C0;
extern NCmdBuf D_01147A50;
s32 func_00295DA8(s32);
s32 printf(const char *, ...);
void *memcpy(void *, const void *, u32);
s32 sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
s32 sceSifWriteBackDCache(void *, s32);
s32 SignalSema(s32);
s32 WaitSema(s32);
extern char D_004004D0[];
extern char D_004004E0[];
extern char D_004004F8[];
extern char D_00400508[];

s32 sceCdApplyNCmd(u8 cmd, const void *data, s32 size) {
    s32 i;

    WaitSema(D_003F9F50);
    D_003F9F48 = 0xE;
    func_00295DA8(0);
    if (D_003F9F40 > 0) {
        printf(D_004004D0);
    }
    sceSifInitRpc(0);
    do {
        i = D_003F9F6C;
    } while (0);
    if (i < 0) {
        while (1) {
            if (sceSifBindRpc(&D_011467C0, 0x80000595, 0) < 0) {
                if (D_003F9F40 > 0) {
                    printf(D_004004E0);
                }
                for (i = 0x100000; i != -1; i--) {
                }
                continue;
            }
            if (D_011467C0.serve != 0) {
                break;
            }
            for (i = 0x100000; i != -1; i--) {
            }
        }
        D_003F9F6C = 0;
    }
    D_01147A50.cmd = cmd;
    D_01147A50.size = size;
    memcpy(D_01147A50.data, data, size);
    if (D_003F9F40 > 0) {
        printf(D_004004F8);
    }
    sceSifWriteBackDCache(&D_01147A50, 0x84);
    while (sceSifCallRpc(&D_011467C0, 0xC, 0, &D_01147A50, 0x84, D_01146540, 4, NULL, NULL) < 0) {
    }
    if (D_003F9F40 > 0) {
        printf(D_00400508);
    }
    SignalSema(D_003F9F50);
    return 1;
}
