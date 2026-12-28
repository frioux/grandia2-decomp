/* Parked: score 10. The victory screen's steps; one branch of the drop search lands two instructions earlier. */
#include "common.h"

#define SIN (*(f32 (**)(s32))0x100A44)
#define COS (*(f32 (**)(s32))0x100598)

typedef struct {
    s32 state;
    s32 timer;
    s32 unk8;
    s32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    s32 exp;
    s32 money;
    s32 skill;
    s32 magic;
    u8 unk30[0x10];
    s32 delays[4];
    u8 unk50[0xC];
    f32 unk5C;
    u8 unk60[0x24];
    f32 unk84;
    f32 unk88;
    u8 unk8C[0x24];
    f32 unkB0;
} Victory;

typedef struct {
    s32 count;
    s32 id;
} Drop;

typedef struct {
    s32 exp;
    s32 money;
    s32 skill;
    s32 magic;
    Drop drops[8];
} Spoils;

typedef struct {
    s32 unk0;
    s32 money;
    s32 skill;
    s32 magic;
} Totals;

typedef struct {
    u8 unk0[0x104];
    s32 unk104;
    u8 unk108[0x14C];
} Actor;

extern Victory *D_001708FC;
extern Spoils D_00165680;
extern Totals D_00164F50;
extern s32 D_00161818;
extern s32 D_00161880;
extern s32 D_00161884;
extern s32 D_001661A8;
extern Actor D_00161B18[];
extern char D_0016ABA0[];
extern char D_0016ABC8[];
extern char D_0016ABF0[];
extern void func_00147FB0(void);
extern void func_00148148(void);
extern void func_00148158(void);
extern s32 func_00148210(s32 *, s32);
extern void func_00148288(s32);
extern void func_001331D8(s32);
extern void func_00117848(s32, s32, u32, s32);
extern s32 SePlay(s32, s32);
extern void SoundSetVolume(s32, s32, s32);
extern void MusicPlayStream(s32);
extern void MessageShow(char *, s32, s32);
extern void MessageClose(void);

#define ADD_CLAMP(total, amount, max) \
    total += amount; \
    if (total < 0) { \
        total = 0; \
    } else if (total > max) { \
        total = max; \
    }

static inline s32 HasDrop(s32 first, u32 count) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_00165680.drops[i].count > 0 && (u32)(D_00165680.drops[i].id - first) < count) {
            break;
        }
    }
    return i < 8;
}

void func_00148470(void) {
    Victory *win = D_001708FC;
    s32 i;

    if (win == 0) {
        return;
    }
    switch (win->state) {
        case 0:
            func_00147FB0();
            win->unk8 = 1;
            win->timer = 0x40;
            win->state++;
        case 1:
            func_00148148();
            if (--win->timer <= 0 && win->unk8 == 0) {
                func_001331D8(0);
                win->timer = 0x40;
                win->state++;
            }
            break;
        case 2:
            if (win->timer >= 0) {
                if (win->timer >= 0x20) {
                    f32 t = 1.0f - COS((win->timer - 0x20) << 9);

                    win->unk5C = t * 640.0f + 52.0f;
                    win->unk88 = t * 1280.0f + 192.0f;
                }
                {
                    f32 t = 1.0f - COS(win->timer << 8);

                    win->unk10 = t * 1280.0f + 48.0f;
                    win->unk14 = t * 2048.0f + 48.0f;
                    win->unk1C = t * 1920.0f + 388.0f;
                }
                if (--win->timer < 0 && D_00165680.drops[0].count > 0) {
                    SePlay(9, 0);
                }
            } else if (D_00161818 & 4) {
                SePlay(2, 0);
                win->timer = 0x20;
                win->state++;
            }
            break;
        case 3:
            if (win->timer >= 0) {
                {
                    f32 t = 1.0f - SIN(win->timer << 9);

                    win->unk84 = win->unk14 = 48.0f - t * 1024.0f;
                }
                {
                    f32 t = 1.0f - COS(win->timer << 9);

                    win->timer--;
                    win->unkB0 = win->unk18 = t * 2048.0f + 48.0f;
                }
            } else {
                ADD_CLAMP(D_00164F50.money, func_00148210(&win->money, D_00165680.money), 9999999);
                ADD_CLAMP(D_00164F50.skill, func_00148210(&win->skill, D_00165680.skill), 99999);
                ADD_CLAMP(D_00164F50.magic, func_00148210(&win->magic, D_00165680.magic), 99999);
                func_00148288(func_00148210(&win->exp, D_00165680.exp));
                if (!(D_00161880 & 3) && (win->money > 0 || win->skill > 0 || win->magic > 0 || win->exp > 0)) {
                    SePlay(0xC, 0);
                }
                if (D_00161818 & 4) {
                    ADD_CLAMP(D_00164F50.money, win->money, 9999999);
                    win->money = 0;
                    ADD_CLAMP(D_00164F50.skill, win->skill, 99999);
                    win->skill = 0;
                    ADD_CLAMP(D_00164F50.magic, win->magic, 99999);
                    win->magic = 0;
                    func_00148288(win->exp);
                    win->exp = 0;
                    SePlay(2, 0);
                    func_00117848(1, 0, 0xFF000000, 0x40);
                    SoundSetVolume(0x7E, 0, 0xDC);
                    win->timer = 0x48;
                    win->state++;
                }
            }
            break;
        case 4:
            if (--win->timer <= 0) {
                if (D_001661A8 != 0) {
                    D_00161B18[win->unkC].unk104 = 0;
                }
                for (i = 0; i < 8; i++) {
                    if (D_00165680.drops[i].count > 0
                        && ((u32)(D_00165680.drops[i].id - 0x33) < 9 || (u32)(D_00165680.drops[i].id - 0x2BD) < 10)) {
                        break;
                    }
                }
                if (i < 8) {
                    win->state = 0x10;
                } else {
                    win->state = 0x20;
                }
            }
            break;
        case 0x10:
            MusicPlayStream(0x299);
            if (!HasDrop(0x2BD, 8)) {
                win->state += 2;
                return;
            }
            MessageShow(D_0016ABA0, 0x28, 0);
            win->timer = 8;
            win->state++;
        case 0x11:
            if (win->timer <= 0) {
                if (D_00161818 & 4) {
                    SePlay(2, 0);
                    win->state++;
                }
            } else if (--win->timer == 0) {
                SePlay(0x1E, 0);
            }
            break;
        case 0x12:
            if (!HasDrop(0x33, 7)) {
                win->state += 2;
                return;
            }
            MessageShow(D_0016ABC8, 0x28, 0);
            win->timer = 8;
            win->state++;
        case 0x13:
            if (win->timer <= 0) {
                if (D_00161818 & 4) {
                    SePlay(2, 0);
                    win->state++;
                }
            } else if (--win->timer == 0) {
                SePlay(0x1E, 0);
            }
            break;
        case 0x14:
            MessageShow(D_0016ABF0, 0x28, 0);
            win->timer = 8;
            win->state++;
        case 0x15:
            if (win->timer <= 0) {
                if (D_00161818 & 4) {
                    SePlay(2, 0);
                    MessageClose();
                    SoundSetVolume(0x7E, 0, 0xC8);
                    win->timer = 0x10;
                    win->state++;
                }
            } else {
                win->timer--;
            }
            break;
        case 0x16:
            if (--win->timer <= 0) {
                win->state = 0x20;
            }
            break;
        case 0x20:
            win->timer = 5;
            win->state++;
        case 0x21:
            if (--win->timer <= 0) {
                (*(void (**)(s32))0x102240)(0x7E);
                func_00148158();
                D_00161884 = 1;
                return;
            }
            break;
    }
    {
        s32 *delay;
        s32 n;
        for (n = 0, delay = win->delays; n < 4; n++, delay++) {
            if (*delay > 0) {
                (*delay)--;
            }
        }
    }
}
