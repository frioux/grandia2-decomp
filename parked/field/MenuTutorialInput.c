/* Score 735: 1 instructions longer than the disc. */
#include "common.h"

typedef struct {
    s32 state;
    s32 unk4;
    s32 page;
    s32 choice;
    f32 x;
    f32 y;
    s32 unk18;
    s32 spin;
    s32 base;
    s32 turn;
    s32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
} MenuWheel;

extern MenuWheel D_00237938;

typedef struct {
    s32 handle;
    s8 state;
    s8 type;
    u8 attr;
    s8 sample;
    s16 voice;
    s16 bank;
    s16 volume;
    s16 unkE;
    s16 pan;
    s16 unk12;
    s16 left;
    s16 right;
    s32 base;
    s32 fadeIndex;
    s32 sound;
    s32 gain;
    s32 target;
    s32 duration;
    s32 position;
    s32 pitch;
    s32 doppler;
    u8 unk3C[0x24];
    s32 core;
    s32 userVolume;
} SdHandle;

typedef struct {
    s8 type;
    u8 attr;
    s8 bank;
    u8 sample;
    union  {
        u32 key;
        struct  {
            u16 duration;
            s16 volume;
        } s;
    } u;
} SdSound;

typedef struct {
    s8 state;
    s8 type;
    u8 unk2;
    u8 result;
    s32 unk4;
    s32 unk8;
    s32 position;
} SdStatus;

extern SdSound *sdSoundTable;
extern SdHandle *sdFindHandle(s32 handle);

typedef struct {
    u16 id;
    u8 flags;
    u8 savedPortrait;
    u8 savedWait;
    u8 savedColor;
    u8 unk6;
    u8 forcedBox;
    u8 *script;
} MsgState;

typedef struct {
    u8 state;
    u8 unk1;
    u16 flags;
    u16 x;
    u16 line;
    u8 rect[4];
    u8 prevX;
    u8 prevLine;
    u8 hasHighlight;
    u8 choice;
    u8 choiceCount;
    u8 pad11[3];
    f32 timer;
    u8 *text;
    u8 *scriptReturn[2];
    u8 *choiceText;
} MsgWindow;

typedef struct {
    u8 kind;
    u8 flags;
    u8 unk2;
    u8 left;
    u8 top;
    u8 right;
    u8 bottom;
    u8 pad7;
    u16 width;
    u8 speed;
    u8 padB;
} MsgBox;

typedef struct {
    u8 face;
    u8 state;
    u8 side;
    u8 unk3;
    u8 loaded;
    u8 named;
    u16 nameLength;
} MsgPortrait;

typedef struct {
    s32 handle;
    s32 sound;
    s32 unk8;
} MsgChannel;

typedef struct {
    s8 used;
    u8 flags;
    s16 sound;
    s8 unk4;
    s8 unk5;
    u16 unk6;
} SndSlot;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 count;
    SndSlot *slots;
    s32 unk10;
    struct  {
        s16 sound;
        s16 unk2;
    } voices[16];
} SndManager;

typedef struct {
    u8 pad0[8];
    s32 held;
    s32 unkC;
    s32 pressed;
} FieldPad;

extern MsgState gMsgState;
extern MsgWindow gMsgWindow;
extern MsgChannel D_00236D28[11];
extern MsgBox D_00236CD0[2];
extern MsgPortrait gMsgPortraits[3];

s32 EvtScnrFlagGet(s32 flag);
SndManager *SndGetManager(void);
s32 SndAlloc(s32 sound);
s32 SndPlay(s32 handle, s32 sound);
s32 SndSetVolume(s32 handle, s32 volume, s32 time);
void SndFree(s32 handle);
extern FieldPad *gFieldPad;
extern u16 gMenuPage;
extern const u8 gMenuWheelPages[];
extern void MsgPlaySound(s32 sound);

inline static s32 Zero(s32 page, s32 other, s32 zero) {
    return (page != 0) ? (other) : (zero);
}

inline static s32 One(s32 page, s32 other, s32 one) {
    return (page != 1) ? (other) : (one);
}

void MenuTutorialInput(void) {
    s32 c;
    if (D_00237938.unk34 < 160.0f) {
        return;
    }
    if (D_00237938.state != 0x10) {
        return;
    }
    if (gFieldPad->pressed & 0xC0) {
        MsgPlaySound(1);
        do {
            do {
                do {
                    if (gFieldPad->pressed & 0x40) {
                        s32 choice = D_00237938.choice;
                        if (choice < 4) {
                            do {
                                {
                                    s32 lo = choice - 1;
                                    s32 hi = choice + 1;
                                    c = (D_00237938.page <= 1) ? (lo) : (hi);
                                }
                            }
                            while (0);
                            D_00237938.choice = c & 3;
                        } else {
                            do {
                                {
                                    s32 lo = choice - 1;
                                    s32 hi = choice + 1;
                                    c = (D_00237938.page <= 1) ? (lo) : (hi);
                                }
                            }
                            while (0);
                            D_00237938.choice = c | 4;
                        }
                        do {
                            {
                                s32 lo = D_00237938.turn - 0x4000;
                                s32 hi = D_00237938.turn + 0x4000;
                                D_00237938.turn = (D_00237938.page <= 1) ? (lo) : (hi);
                            }
                        }
                        while (0);
                    } else {
                        s32 choice = D_00237938.choice;
                        if (choice < 4) {
                            do {
                                {
                                    s32 lo = choice + 1;
                                    s32 hi = choice - 1;
                                    c = (D_00237938.page <= 1) ? (lo) : (hi);
                                }
                            }
                            while (0);
                            D_00237938.choice = c & 3;
                        } else {
                            do {
                                {
                                    s32 lo = choice + 1;
                                    s32 hi = choice - 1;
                                    c = (D_00237938.page <= 1) ? (lo) : (hi);
                                }
                            }
                            while (0);
                            D_00237938.choice = c | 4;
                        }
                        do {
                            {
                                s32 lo = D_00237938.turn + 0x4000;
                                s32 hi = D_00237938.turn - 0x4000;
                                D_00237938.turn = (D_00237938.page <= 1) ? (lo) : (hi);
                            }
                        }
                        while (0);
                    }
                }
                while (0);
            }
            while (0);
        }
        while (0);
        if (D_00237938.turn < (-0x10000)) {
            D_00237938.turn += 0x10000;
        } else
            if (D_00237938.turn > 0x10000) {
            D_00237938.turn -= 0x10000;
        }
    }
    if (gFieldPad->pressed & 0x30) {
        MsgPlaySound(1);
        if (!(D_00237938.page & 1)) {
            if (gFieldPad->pressed & 0x20) {
                D_00237938.choice = Zero(D_00237938.page++, D_00237938.choice - 4, D_00237938.choice + 4);
                D_00237938.spin += 8224.0f;
            } else {
                if (D_00237938.choice < 4) {
                    D_00237938.choice = Zero(D_00237938.page, D_00237938.choice - 2, D_00237938.choice + 2) & 3;
                } else {
                    D_00237938.choice = Zero(D_00237938.page, D_00237938.choice - 2, D_00237938.choice + 2) | 4;
                }
                D_00237938.page--;
                D_00237938.spin += -24544.0f;
            }
        } else {
            if (gFieldPad->pressed & 0x20) {
                if (D_00237938.choice < 4) {
                    D_00237938.choice = One(D_00237938.page, D_00237938.choice - 2, D_00237938.choice + 2) & 3;
                } else {
                    D_00237938.choice = One(D_00237938.page, D_00237938.choice - 2, D_00237938.choice + 2) | 4;
                }
                D_00237938.page++;
                D_00237938.spin += 24544.0f;
            } else {
                D_00237938.choice = One(D_00237938.page--, D_00237938.choice + 4, D_00237938.choice - 4);
                D_00237938.spin += -8224.0f;
            }
        }
        D_00237938.page &= 3;
        if (D_00237938.spin > 0x10000) {
            D_00237938.spin -= 0x10000;
        } else
            if (D_00237938.spin < (-0x10000)) {
            D_00237938.spin += 0x10000;
        }
    }
    D_00237938.choice &= 7;
    if (gFieldPad->pressed & 4) {
        MsgPlaySound(2);
        switch (D_00237938.page) {
            case 0:
                D_00237938.base = 0;
                break;
            case 1:
                D_00237938.base = 0x2020;
                break;
            case 2:
                D_00237938.base = 0x8000;
                break;
            case 3:
                D_00237938.base = -0x5FE0;
                break;
        }
        if (D_00237938.page < 2) {
            D_00237938.unk28 = D_00237938.choice << 14;
        } else {
            D_00237938.unk28 = ((D_00237938.choice - 2) & 3) << 14;
        }
        D_00237938.turn = 0;
        D_00237938.spin = 0;
        gMenuPage = gMenuWheelPages[D_00237938.choice] << 12;
    }
}
