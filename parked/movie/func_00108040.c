// Parked: score 835.
#include "common.h"

typedef struct {
    u8 pad0[4];
    s32 name;
    u8 id;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u16 endResult;
    u16 skipResult;
    u16 volume;
} Movie;

typedef struct PlayerVtbl PlayerVtbl;

typedef struct {
    PlayerVtbl *vtbl;
} Player;

struct PlayerVtbl {
    u8 pad0[0x14];
    void (*destroy)(Player *);
    void (*open)(Player *, s32);
    void (*stop)(Player *);
    s32 (*getStatus)(Player *);
    void (*getTime)(Player *, s32 *, s32 *);
    void (*pause)(Player *, s32);
    void (*setVolume)(Player *, s32);
};

typedef struct {
    u8 pad0[0x14];
    void *buffer;
} PlayerParams;

typedef struct {
    s32 pad[3];
    s32 unkC;
} Surface;

extern Movie D_0010B280[];
extern Player *D_0010C4E4;
extern s32 D_0010CB88;
extern u16 D_0010CB8C;
extern s32 D_0010CB90;
extern s32 D_0010CB94;
extern u8 D_0010CB9A;
extern s32 D_0010CBA0[];
extern s32 D_0010CBB8[];
extern s32 *D_0010BC84;
extern u8 D_0010BC88[];
extern u8 D_0010CC10[];
extern u8 D_0010CC40[];
extern u8 D_0010D080[];
extern void *D_0010D0B8;
extern s32 D_0010D0BC;
extern PlayerParams D_0010D0D0;
extern u16 D_0010D0F8[];
extern void func_001098E8(void);
extern void func_001087B0(void);
extern void func_00108940(void);
extern void func_00108998(void);
extern s32 func_00108DB8(void);

s32 func_00108040(s32 arg0) {
    s32 i;

    func_001098E8();
    (*(void (**)(char *))0x103E40)(STR_0010C810);
    D_0010CB94 = 0;
    D_0010CB88 = arg0 & 0x7FFF;
    D_0010CB8C = arg0 & 0x8000;
    for (i = 0; i < 128; i++) {
        if (D_0010B280[i].id == D_0010CB88) {
            D_0010CB88 = i;
            break;
        }
    }
    if (i == 128) {
        return D_0010CB8C != 0 ? 0 : 3;
    }
    for (i = 0; i < 128; i++) {
        D_0010D0F8[i] = 0;
    }
    if (D_0010B280[D_0010CB88].unkC == 0) {
        (*(void (**)(char *))0x100300)(STR_0010C820);
    } else {
        (*(void (**)(char *))0x100300)(STR_0010C828);
    }
    if (D_0010CB8C == 0) {
        func_001087B0();
    }
    func_00108940();
    if (**(s32 **)0x104018 != 0) {
        D_0010CB9A = 2;
    } else {
        D_0010CB9A = 0xB;
    }
    if (D_0010B280[D_0010CB88].id == D_0010CB9A) {
        D_0010D0B8 = (*(void *(**)(s32))0x1017A8)(0x100800);
        if (D_0010D0B8 != NULL) {
            if (D_0010CB8C == 0) {
                (*(void (**)(void *, s32))0x100720)(D_0010CC40, 0x10);
                (*(void (**)(void *, s32))0x100724)(D_0010D0B8, 0x100800);
            }
            (*(void (**)(void *, void *, s32, s32, s32))0x100A18)(D_0010CC10, D_0010D0F8, 0x101, 8, 8);
            (*(void (**)(void *, void *, s32, s32))0x100A20)(D_0010D080, D_0010CC10, 0, 0x40800000);
            (*(void (**)(void *, char *, s32, s32))0x100A20)(D_0010D080 + 0xC, STR_0010C830, 1, 0x800000);
            D_0010D0BC = (*(s32 (**)(void *))0x10077C)(D_0010BC88);
            if (D_0010D0BC == -1) {
                (*(void (**)(void *))0x101798)(D_0010D0B8);
                (*(void (**)(void))0x101708)();
            }
            (*(void (**)(void *))0x100A14)(D_0010BC88);
        } else {
            (*(void (**)(void))0x101708)();
        }
    } else {
        D_0010D0B8 = (*(void *(**)(s32))0x1017A8)(0x1000);
        if (D_0010D0B8 != NULL) {
            if (D_0010CB8C == 0) {
                (*(void (**)(void *, s32))0x100720)(D_0010CC40, 0x10);
                (*(void (**)(void *, s32))0x100724)(D_0010D0B8, 0x1000);
            }
            (*(void (**)(void *, void *, s32, s32, s32))0x100A18)(D_0010CC10, D_0010D0F8, 0x101, 8, 8);
            (*(void (**)(void *, void *, s32, s32))0x100A20)(D_0010D080, D_0010CC10, 0, 0x40800000);
            (*(void (**)(void *, void *, s32, s32))0x100A20)(D_0010D080 + 0xC, D_0010CC10, 1, 0x40800000);
            D_0010D0BC = (*(s32 (**)(void *))0x10077C)(D_0010BC88);
            if (D_0010D0BC == -1) {
                (*(void (**)(void *))0x101798)(D_0010D0B8);
                (*(void (**)(void))0x101708)();
            }
            (*(void (**)(void *))0x100A14)(D_0010BC88);
        } else {
            (*(void (**)(void))0x101708)();
        }
    }
    if (D_0010B280[D_0010CB88].unk9 == 0) {
        for (i = 0; i < 6; i++) {
            D_0010CBA0[i] = D_0010BC84[i];
        }
        for (i = 0; i < 6; i++) {
            D_0010BC84[i] = 0;
        }
        for (i = 0; i < 6; i++) {
            D_0010CBB8[i] = D_0010BC84[i];
        }
    }
    for (;;) {
        (*(void (**)(void))0x102230)();
        if (func_00108DB8() < 0) {
            break;
        }
        (*(void (**)(void))0x103E04)();
        (*(void (**)(void))0x100AB0)();
    }
    (*(void (**)(void))0x100AB0)();
    if (D_0010C4E4 != NULL) {
        D_0010C4E4->vtbl->stop(D_0010C4E4);
        D_0010C4E4->vtbl->destroy(D_0010C4E4);
        (*(void (**)(void *))0x101798)(D_0010D0D0.buffer);
        D_0010C4E4 = NULL;
        (*(void (**)(void))0x10152C)();
        (*(void (**)(void))0x103E04)();
        (*(void (**)(void))0x100AB0)();
    }
    ((volatile s32 *)D_0010BC84)[0] = 0xF1F;
    ((volatile s32 *)D_0010BC84)[5] = 0xF0F;
    ((volatile s32 *)D_0010BC84)[4] = 0xF1F;
    ((volatile s32 *)D_0010BC84)[1] = 0xF0F;
    ((volatile s32 *)D_0010BC84)[2] = 0xF1F;
    ((volatile s32 *)D_0010BC84)[3] = 0xF0F;
    (*(s32 (**)(void))0x101538)();
    if (D_0010B280[D_0010CB88].id == D_0010CB9A) {
        (*(void (**)(void *))0x101798)(D_0010D0B8);
        (*(s32 (**)(void *))0x1008AC)(D_0010BC88);
    } else {
        (*(void (**)(void *))0x101798)(D_0010D0B8);
        (*(s32 (**)(void *))0x1008AC)(D_0010BC88);
    }
    if (D_0010CB8C == 0) {
        func_00108998();
    }
    (*(void (**)(void))0x100AB0)();
    if (D_0010CB8C != 0) {
        D_0010CB90 = (u8)D_0010CB90;
        if (D_0010CB90 == 3) {
            D_0010CB90 = 0x20000;
        }
    } else {
        D_0010CB90 = (D_0010CB90 >> 8) & 0xFF;
        if (arg0 == 1) {
            D_0010CB90 = 0x4B0003;
        }
    }
    if (D_0010CB90 == 0xFF) {
        D_0010CB90 = -1;
    }
    return D_0010CB90;
}
