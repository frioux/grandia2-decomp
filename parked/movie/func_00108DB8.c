// Parked: score 20.
#include "common.h"
#include "slots.h"

typedef struct {
    u16 volume;
    u16 unk2;
    s32 name;
    u8 id;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u16 endResult;
    u16 skipResult;
    u8 pad12[2];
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
    s32 type;
    s32 unk4;
    s32 width;
    s32 height;
    s32 unk10;
    void *buffer;
    s32 bufferSize;
    s32 unk1C;
    s32 unk20;
} PlayerParams;

typedef struct {
    u8 pad0[8];
    s32 repeat;
    s32 unkC;
    s32 pressed;
} Pad;

extern Movie D_0010B280[];
extern Player *D_0010C4E4;
extern s32 D_0010C4E0;
extern s32 D_0010CA80;
extern s32 *D_0010CA84;
extern char D_0010CA88[];
extern s32 D_0010CB88;
extern u16 D_0010CB8C;
extern s32 D_0010CB90;
extern s32 D_0010CB94;
extern u16 D_0010CB98;
extern s32 D_0010CBA0;
extern s32 D_0010CBB8;
extern PlayerParams D_0010D0D0;
extern void func_001097D8(void);
extern void func_00108A38(s32 name, s32 arg1, u8 stereo, u8 mode);
extern void func_00109390(s32, s32, s32 *, s32 *, s32 *, s32 *);
extern void func_00109478(void);

s32 func_00108DB8(void) {
    s32 samples;
    s32 rate;
    s32 hours;
    s32 minutes;
    s32 seconds;
    s32 centis;
    s32 stop = 0;
    s32 status;
    s32 frames;
    s32 extra;
    s32 value;
    Pad *pad0;
    Pad *pad1;

    func_00256BB8();
    pad0 = pdGetPeripheral(6);
    pad1 = padGetPeripheral(0);
    if (**(s32 **)0x104014 > 0) {
        if (pad0->pressed & 8) {
            if (D_0010C4E4 != NULL) {
                (*(void (**)(Player *, s32))movSetBrightnessSlot)(D_0010C4E4, 0);
            }
            D_0010CB90 = D_0010B280[D_0010CB88].skipResult;
            stop = 1;
        }
        if (pad0->pressed & 0x400) {
            D_0010CB94 = (D_0010CB94 + 1) & 1;
        }
        if (pad0->pressed & 0x200) {
            if (D_0010C4E4 != NULL) {
                (*(void (**)(Player *, s32))movSetBrightnessSlot)(D_0010C4E4, 0);
            }
            D_0010CB90 = 0;
            stop = 1;
        }
        if (pad0->pressed & 0x10) {
            (*(void (**)(s32, u32))func_00250730Slot)(0, 0xFFFFFFFFu);
        }
        if (pad0->repeat & 0x40) {
            D_0010CB98--;
        }
        if (pad0->repeat & 0x80) {
            D_0010CB98++;
        }
    }
    if (D_0010C4E4 == NULL) {
        Movie *movie = &D_0010B280[D_0010CB88];
        s32 a = movie->unkB;

        D_0010CB98 = movie[1].volume;
        func_00108A38(D_0010B280[D_0010CB88].name, a, movie->unk9, movie->unkD);
    }
    if (**(s32 **)0x104014 > 0 && (pad0->pressed & 4) && D_0010C4E4 != NULL) {
        D_0010C4E0 = D_0010C4E0 != 1;
        D_0010C4E4->vtbl->pause(D_0010C4E4, D_0010C4E0);
    }
    if (stop == 0 && (pad1->pressed & 8) && D_0010CB8C == 0) {
        if (D_0010C4E4 != NULL) {
            (*(void (**)(Player *, s32))movSetBrightnessSlot)(D_0010C4E4, 0);
        }
        D_0010CB90 = D_0010B280[D_0010CB88].skipResult;
        stop = 1;
    }
    if (D_0010C4E4 != NULL) {
        status = D_0010C4E4->vtbl->getStatus(D_0010C4E4);
        if ((u32)(status - 3) < 2) {
            (*(void (**)(Player *, s32))movSetBrightnessSlot)(D_0010C4E4, 0);
            stop = 1;
            D_0010CB90 = D_0010B280[D_0010CB88].endResult;
        }
        D_0010C4E4->vtbl->setVolume(D_0010C4E4, (s16)D_0010CB98);
    }
    if (D_0010CB94 != 0) {
        if (D_0010C4E4 != NULL) {
            D_0010C4E4->vtbl->getTime(D_0010C4E4, &samples, &rate);
            func_00109390(rate, samples, &hours, &minutes, &seconds, &centis);
            frames = minutes * 6000 + seconds * 100 + centis;
            extra = (*(s32 (**)(Player *))func_002569A8_2Slot)(D_0010C4E4);
        }
        (*(void (**)(s32, s32 *))func_0025F2C8Slot)(D_0010CA80, D_0010CA84);
        (*(void (**)(char *, char *, s32))sprintfSlot)(D_0010CA88, STR_0010C890, **(s32 **)0x104018);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20001, D_0010CA88);
        (*(void (**)(char *, char *, s32, s32))sprintfSlot)(D_0010CA88, STR_0010C8A8, D_0010CBA0, D_0010CBB8);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20002, D_0010CA88);
        (*(void (**)(char *, char *, s32, s32))sprintfSlot)(D_0010CA88, STR_0010C8C8, D_0010D0D0.bufferSize, *D_0010CA84);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20003, D_0010CA88);
        (*(void (**)(char *, char *, s32))sprintfSlot)(D_0010CA88, STR_0010C8E0, status);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20004, D_0010CA88);
        (*(void (**)(char *, char *, s32, s32, s32, s32, s32))sprintfSlot)(D_0010CA88, STR_0010C8F0, hours, minutes,
                                                                      seconds, centis, frames);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20005, D_0010CA88);
        (*(void (**)(char *, char *, s32))sprintfSlot)(D_0010CA88, STR_0010C918, extra);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20006, D_0010CA88);
        (*(void (**)(char *, char *, s32))sprintfSlot)(D_0010CA88, STR_0010C928, (s16)D_0010CB98);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20007, D_0010CA88);
        (*(void (**)(char *, char *, s32))sprintfSlot)(D_0010CA88, STR_0010C938, D_0010CBA0);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20008, D_0010CA88);
        value = njCalcTexture(0);
        (*(void (**)(char *, char *, s32))sprintfSlot)(D_0010CA88, STR_0010C950, value);
        (*(void (**)(s32, char *))njPrintCSlot)(0x20009, D_0010CA88);
    }
    func_00109478();
    func_001097D8();
    movUpdate();
    return stop ? -1 : 0;
}
