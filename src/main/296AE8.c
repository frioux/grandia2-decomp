/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    u32 header[9];
    void *serve;
} sceSifClientData;
typedef struct {
    u8 c[8];
} Str8;

#define UNCACHED(p) ((u32)(p) | 0x20000000)
extern s32 D_003F9F40;
extern s32 D_003F9F54;
extern s32 D_01147500[];
extern sceSifClientData D_01147920;
s32 func_00295EB8(s32);
void printf(const char *, ...);
s32 sceSifCallRpc(sceSifClientData *, s32, s32, void *, s32, void *, s32, void *, void *);
void SignalSema(s32);
extern char D_00400490[];
extern char D_004004B0[];

s32 sceCdReadClock(Str8 *out) {
    s32 r;

    if (func_00295EB8(0xF) == 0) {
        return 0;
    }
    if (D_003F9F40 > 0) {
        printf(D_00400490);
    }
    if (sceSifCallRpc(&D_01147920, 1, 0, NULL, 0, D_01147500, 0x10, NULL, NULL) < 0) {
        SignalSema(D_003F9F54);
        return 0;
    }
    *out = *(Str8 *)UNCACHED(&D_01147500[1]);
    if (D_003F9F40 > 0) {
        printf(D_004004B0);
    }
    r = *(s32 *)UNCACHED(D_01147500);
    SignalSema(D_003F9F54);
    return r;
}

typedef struct {
    u16 id;
    u16 size;
    u8 data[0x80];
} Request;

extern s32 D_003F9F48;
extern s32 D_003F9F50;
extern s32 D_003F9F6C;
extern sceSifClientData D_011467C0;
extern Request D_01147A50;
extern s32 D_01146540[];
extern char D_004004D0[];
extern char D_004004E0[];
extern char D_004004F8[];
extern char D_00400508[];
s32 func_00295DA8(s32);
void sceSifInitRpc(s32);
s32 sceSifBindRpc(sceSifClientData *, u32, s32);
void sceSifWriteBackDCache(void *, s32);
void *memcpy(void *, const void *, u32);
s32 WaitSema(s32);

/* Send a parameter block to the CD/DVD server. */
s32 sceCdApplyNCmd(u8 id, const void *data, u32 size) {
    s32 i;

    WaitSema(D_003F9F50);
    D_003F9F48 = 0xE;
    func_00295DA8(0);
    if (D_003F9F40 > 0) {
        printf(D_004004D0);
    }
    sceSifInitRpc(0);
    if (D_003F9F6C < 0) {
        for (;;) {
            if (sceSifBindRpc(&D_011467C0, 0x80000595, 0) < 0) {
                if (D_003F9F40 > 0) {
                    printf(D_004004E0);
                }
                for (i = 0x100000; i != -1; i--) {
                }
                continue;
            }
            if (D_011467C0.serve != 0) {
                D_003F9F6C = 0;
                break;
            }
            for (i = 0x100000; i != -1; i--) {
            }
        }
    }
    D_01147A50.id = id;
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
