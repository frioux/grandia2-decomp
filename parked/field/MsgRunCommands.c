/* PARKED at score 1915 (7036 bytes, as the disc). The dispatch, frame and every
 * case are in place. What differs: the register of the loop's last test of
 * D_00236DFC (48 places, t0 for v0) and of a few HIGH/address reloads before it
 * (the reload registers go round in order, so one cause); in case 0x06 the
 * byte is read into a2 and copied to a1; register numbering where 0x16 sub 2
 * restores the saved words and in the picture subcodes.
 *
 * From cc1's dumps (-dg -dG -dL): where registers differ, the disc loads the
 * %hi of D_0023A360 (0x0E, 0x0F sub 7, 0x16 sub 2) with reload registers (a3,
 * t1) and ours with local-alloc's v0/a1. So in the original that %hi was
 * probably one global pseudo that got no register; what made it one is not
 * found (a second read on one path does not). Also tried: every main loop
 * form, constant-address and array declarations of D_0023A360, and nosched. */
#include "common.h"

typedef struct  {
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
typedef struct  {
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
typedef struct  {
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

typedef struct  {
    u16 id;
    u8 flags;
    u8 savedPortrait;
    u8 savedWait;
    u8 savedColor;
    u8 unk6;
    u8 forcedBox;
    u8 *script;
} MsgState;
typedef struct  {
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
typedef struct  {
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
typedef struct  {
    u8 face;
    u8 state;
    u8 side;
    u8 unk3;
    u8 loaded;
    u8 named;
    u16 nameLength;
} MsgPortrait;
typedef struct  {
    s32 handle;
    s32 sound;
    s32 unk8;
} MsgChannel;
typedef struct  {
    s8 used;
    u8 flags;
    s16 sound;
    s8 unk4;
    u8 pad5[3];
} SndSlot;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 count;
    SndSlot *slots;
} SndManager;
typedef struct  {
    u8 pad0[8];
    s32 held;
    s32 unkC;
    s32 pressed;
} FieldPad;
extern MsgState D_00236CC0;
extern MsgWindow D_00236CE8;
extern MsgChannel D_00236D28[11];
extern MsgBox D_00236CD0[2];
extern MsgPortrait D_00236D10[3];

s32 EvtScnrFlagGet(s32 flag);
SndManager *func_0019C260(void);
s32 SndAlloc(s16 sound);
void SndPlay(s32 handle, s16 sound);
void SndSetVolume(s32 handle, s32 volume, s32 time);
void SndFree(s32 handle);
typedef struct  {
    u8 pad0[0x1C];
    u16 hpMax;
    s16 hp;
    u16 unk20;
    u16 unk22;
    u16 unk24;
    u16 unk26;
    u8 pad28[0x25];
    u8 unk4D[6];
    u8 unk53[6];
    u8 pad59[0xE];
    u8 status;
    u8 pad68[4];
} Member;
typedef struct  {
    s32 mode;
    s32 time;
    f32 blend;
    f32 to[4];
    f32 amount;
    f32 from[4];
} MsgCamera;
typedef struct  {
    u16 id;
    u16 unk2;
    u16 unk4;
    u8 unk6;
    s8 state;
    s8 unk8;
    u8 pad9;
    u16 unkA;
    s8 unkC;
    u8 padD;
    u16 unkE;
    u16 unk10;
} MsgPicture;
typedef struct  {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    s8 unk6[4];
    s8 unkA[4];
} MsgMarks;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} MsgShopArgs;
extern u8 *D_00236E24;
extern u8 D_00236DFC;
extern u8 D_00236DFD;
extern u8 D_00236E09;
extern u16 D_00236E12;
extern s32 D_00236E78;
extern u8 D_00236E8F;
extern u16 D_00236E90;
extern f32 D_00236EA0;
extern MsgCamera D_00236DC8;
extern MsgMarks D_00236DB8;
extern MsgShopArgs D_00237168;
extern s32 D_00237388;
extern MsgPicture D_002381D0[8];
extern u8 gFieldMenuOpen;
extern u8 gFieldShopOpen;
extern u16 D_002397EC;
extern u8 gFieldExit;
extern s32 D_00239830;
extern FieldPad *D_00239834;
extern u8 gFieldNextProgram;

typedef struct  {
    u8 unk0[4];
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10[0x12];
    u8 unk22;
    u8 unk23;
    u8 vars[0x400];
} SaveData;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} SavePoints;
extern SaveData *D_0023A358;
extern Member *D_0023A360;
extern u8 *D_0023A374;
extern u8 *D_0023A378;
extern u8 *D_0023A380;
extern u8 *D_00236E3C;
extern u8 *D_0023A3B4;
extern u8 *D_0023A3B8;
extern u8 *D_0023A3BC;
extern u8 *D_0023A3C0;
extern s32 *D_0023A3C4;

void MsgClose(void);
u8 *MsgCommandJump(u8 *p);
u8 *MsgReadU16(u8 *p, u16 *value);
u8 *MsgReadU32(u8 *p, u32 *value);
void MsgNextSpeaker(u8 kind);
void MsgPlayChannelSound(s32 channel, s16 sound, s32 volume);
void MsgPortraitSet(u8 face, u8 side);
void MsgSystemBox(void);
void SaveCountAdd(s16 index);
void SaveCountRemove(s16 index);
void SaveCountTest(s16 index);
void SaveWordToVar(void);
u8 *ScriptFlagOp(u8 *p);
u32 ScriptVarRead(u8 width, u16 offset);
void ScriptVarWrite(u8 width, u16 offset, u32 value);
void ScriptVarClear(s8 arg);
u8 *MsgVarCommand(u8 *p, s32 width);
void EvtScnrFlagSet(s32 flag, s32 value);
void func_001925E8(s32 arg);
void func_00192600(s32 arg);
void MsgChoiceBegin(void);
void MsgPageEnd(void);
void func_001956E8(s32 arg);
void MsgSkipPage(s32 arg);
void func_0019A870(MsgShopArgs *args);
void func_0019A9F8(MsgShopArgs *args);
void func_0019DE98(u8 a, u8 b, u8 c);
void func_0019E508(u8 a, s32 b);
void func_0019EAD8(s32 arg);
void func_0019EB10(s32 arg);
void func_001A08A8(s32 a, s32 b, s32 c);
void func_001A1E50(s32 arg);
void func_001A2628(void);
void func_001A3E50(s32 a);
void func_001B74A8(s32 arg);
void func_001B7E70(void);
void EvtMsgTileGridClear(void);
s32 func_001C8838(s32 member, u16 arg);
void func_001C8878(u8 a, s32 member);
void func_001C8998(Member *m, s32 a, u16 b, s32 c);
void func_001C9288(Member *m, s32 a, s32 b, s32 c, s32 d);
void ChrTenantSetArea(s32 a, u8 b);
s32 ChrTenantFindById(u8 a);
s32 func_001D5278(u16 a, u8 b);
u8 *OccFindById(s32 id);
void func_001E4248(s16 id);
void OccMapJumpRequest(s32 id, u16 a, u16 b);
s8 *OccsFindById(s32 id);
void OccsWakeById(s16 id);
void FldMoveCmdGlobalAdd11(s32 a, s32 b);
void FldMoveCmdGlobalAdd12(s32 a, f32 b);
s32 func_001FB0E8(s32 arg);
void func_00204B60(s32 arg);
void func_00204BB8(s32 arg);
void func_00213CA8(s32 arg);
void func_0020CCB0(u8 member);
void func_0020CD48(u8 member);
void func_0020CE58(u8 member, u8 arg);
void func_0020CF50(u8 member);
void func_0020D130(u8 member);

void MsgRunCommands(void) {
    u8 b[16];
    u16 w[8];
    u32 value[0x4C];
    SdStatus status;
    Member record;
    SdStatus stream;
    s32 thread;
    Member *m;
    MsgCamera *camera = &D_00236DC8;
    s32 i;
    thread = (*((s32 (**)(void)) 0x101828))();
    D_00236DFD = 1;
    do {
        switch (*(D_00236E24++)) {
            case 0x03: {
                u8 *p = D_00236E24;
                u8 *next;
                u32 op;
                u32 flag;
                b[0] = *p;
                op = (b[0] & 0xF0) >> 4;
                if (op < 4) {
                    next = MsgCommandJump(p);
                    D_00236E24 = next;
                    if (p < next) {
                        break;
                    }
                    return;
                } else
                    if (op == 4) {
                    D_00236E24 = p + 1;
                    D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                    flag = w[0] >> 13;
                    w[1] = w[0] & 0x1FFF;
                    b[1] = flag;
                    if (flag != 0) {
                        if (EvtScnrFlagGet(w[1]) == 0) {
                            D_00236E24 -= 4;
                            return;
                        }
                    } else
                        if (EvtScnrFlagGet(w[1]) != 0) {
                        D_00236E24 -= 4;
                        return;
                    }
                } else
                    if (op == 5) {
                    u32 n;
                    D_00236E24 = p + 1;
                    D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                    n = w[0];
                    if (n != 0) {
                        n = (*((s32 (**)(void)) 0x101970))() % w[0];
                    }
                    w[1] = n;
                    ScriptVarWrite(2, 0x120, w[1]);
                }
                break;
            }
            case 0x04:
                D_00236E12 = (*(D_00236E24++)) << 8;
                break;
            case 0x05:
                b[0] = *(D_00236E24++);
                b[1] = *(D_00236E24++);
                switch (b[0]) {
                case 0:
                    func_001E4248(D_00236E12 + b[1]);
                    return;
                case 1:
                    OccsWakeById(D_00236E12 + b[1]);
                    return;
                case 2: {
                    u8 *actor = OccFindById(D_00236E12 + b[1]);
                    if ((actor != ((void *) 0)) && ((*((u16 *) (actor + 0x16))) & 0x10)) {
                        D_00236E24 -= 3;
                        return;
                    }
                    break;
                }
                case 3: {
                    s8 *busy = OccsFindById(D_00236E12 + b[1]);
                    if ((busy != ((void *) 0)) && ((*busy) != 0)) {
                        D_00236E24 -= 3;
                        return;
                    }
                    break;
                }
            }
                break;
            case 0x06: {
                s32 found;
                D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                {
                    u8 c = *(D_00236E24++);
                    b[0] = c;
                    found = func_001D5278(w[0], c);
                }
                if (found != 0) {
                    ChrTenantSetArea(found, b[0]);
                }
                break;
            }
            case 0x07:
                b[0] = *(D_00236E24++);
                switch (b[0]) {
                case 0:
                    func_00204B60(D_00237388);
                    D_00236E24 += 4;
                    MsgClose();
                    return;
                case 1:
                    func_00204BB8(D_00237388);
                    D_00236E24 += 4;
                    MsgClose();
                    return;
                case 2:
                    gFieldShopOpen = 1;
                    D_00239830 = -1;
                    D_00236E24 += 4;
                    func_001A3E50(1);
                    return;
                case 3:
                    D_00237168.unk4 = *(D_00236E24++);
                    D_00237168.unk8 = *(D_00236E24++);
                    D_00237168.unkC = *(D_00236E24++);
                    D_00237168.unk10 = *(D_00236E24++);
                    func_0019A870(&D_00237168);
                    return;
                case 4:
                    func_0019A9F8(&D_00237168);
                    D_00236E24 += 4;
                    return;
                case 5:
                    b[1] = *(D_00236E24++);
                    b[2] = *(D_00236E24++);
                    ScriptVarWrite(0, 0x120, b[1]);
                    func_001FB0E8(ChrTenantFindById(b[2]));
                    D_00236E24 += 2;
                    return;
                case 6:
                    gFieldExit = 1;
                    gFieldNextProgram = 5;
                    return;
                case 7:
                    gFieldExit = 1;
                    gFieldNextProgram = 2;
                    return;
            }
                break;
            case 0x00:
            case 0x01:
            case 0x02:
                MsgClose();
                return;
            case 0x08:
                D_00236E24 = MsgVarCommand(D_00236E24, 0);
                break;
            case 0x09:
                D_00236E24 = MsgVarCommand(D_00236E24, 1);
                break;
            case 0x0A:
                D_00236E24 = MsgVarCommand(D_00236E24, 2);
                break;
            case 0x0B:
                D_00236E24 = ScriptFlagOp(D_00236E24);
                break;
            case 0x0C:
                b[0] = *(D_00236E24++);
                ScriptVarClear(b[0]);
                break;
            case 0x0D:
                b[0] = *(D_00236E24++);
                if (b[0] < 2) {
                f32 s;
                camera->amount = ((camera->amount - camera->blend) * (camera->time * 0.0625f)) + camera->blend;
                s = ((*((f32 (**)(s32)) 0x100598))(camera->time << 11) + 1.0f) * 0.5f;
                camera->from[0] = ((camera->to[0] - camera->from[0]) * s) + camera->from[0];
                camera->from[1] = ((camera->to[1] - camera->from[1]) * s) + camera->from[1];
                camera->from[2] = ((camera->to[2] - camera->from[2]) * s) + camera->from[2];
                camera->from[3] = ((camera->to[3] - camera->from[3]) * s) + camera->from[3];
            }
                if (b[0] == 0) {
                D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                D_00236E24 = MsgReadU16(D_00236E24, &w[1]);
                D_00236E24 = MsgReadU16(D_00236E24, &w[2]);
                D_00236E24 = MsgReadU16(D_00236E24, &w[3]);
                camera->mode = 2;
                camera->time = 16;
                camera->blend = 1.0f;
                camera->to[0] = w[0];
                camera->to[1] = w[1];
                camera->to[2] = w[2];
                camera->to[3] = w[3];
            } else
                if (b[0] == 1) {
                camera->mode = 1;
                camera->time = 16;
                camera->blend = 0;
                camera->to[3] = camera->to[2] = 600.0f;
            } else
                if (b[0] == 2) {
                b[1] = *(D_00236E24++);
                func_00213CA8(b[1]);
            } else
                if (b[0] == 3) {
                b[1] = *(D_00236E24++);
                func_001B74A8(b[1]);
            } else
                if (b[0] == 4) {
                FldMoveCmdGlobalAdd11(0, 0);
                FldMoveCmdGlobalAdd12(30, 0.0f);
            } else
                if (b[0] == 5) {
                FldMoveCmdGlobalAdd11(0, 0);
                FldMoveCmdGlobalAdd12(30, 1.0f);
            } else
                if (b[0] == 6) {
                func_001B7E70();
            }
                break;
            case 0x0E: {
                b[0] = *(D_00236E24++);
                if (b[0] == 5) {
                    D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                } else
                    if (b[0] == 6) {
                    b[1] = *(D_00236E24++);
                    D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                } else {
                    D_00236E24 += 2;
                }
                for (i = 0, m = D_0023A360; i < 7; i++, m++) {
                    (*((void *(**)(void *, void *, s32)) 0x1019A0))(&record, m, sizeof(Member));
                    func_001C9288(&record, 0, 0, 0, 3);
                    if (b[0] < 2) {
                        m->hp = record.hpMax;
                    }
                    if ((b[0] == 0) || (b[0] == 2)) {
                        m->unk22 = record.unk20;
                    }
                    if ((b[0] == 0) || (b[0] == 3)) {
                        m->unk26 = record.unk24;
                    }
                    if ((b[0] == 0) || (b[0] == 4)) {
                        m->status = 0;
                    }
                    if ((b[0] == 5) && (!(m->status & 0x80))) {
                        if (w[0] == 0) {
                            m->hp = ((s16) record.hpMax) >> 1;
                        } else {
                            m->hp -= w[0];
                            if (m->hp <= 0) {
                                m->hp = 0;
                                m->status |= 0x80;
                            }
                        }
                    }
                    if ((b[0] == 6) && ((b[1] - 1) == i)) {
                        m->hp = w[0];
                        if (m->hp <= 0) {
                            m->hp = 0;
                            m->status |= 0x80;
                        }
                        if (m->hp > ((s16) record.hpMax)) {
                            m->hp = record.hpMax;
                        }
                    }
                }
                break;
            }
            case 0x0F: {
                b[3] = *(D_00236E24++);
                b[0] = (b[3] & 0xE0) >> 5;
                b[1] = (b[3] & 0x18) >> 3;
                b[2] = b[3] & 7;
                switch (b[0]) {
                    case 0:
                        func_0020D130(b[2]);
                    case 5:
                    case 6:
                        func_001C8878(b[1], b[2] - 1);
                        break;
                    case 1:
                        func_0020CF50(b[2]);
                        break;
                    case 2:
                        func_0020CCB0(b[2]);
                        break;
                    case 3:
                        b[4] = *(D_00236E24++);
                        func_0020CE58(b[2], b[4]);
                        break;
                    case 4:
                        func_0020CD48(b[2]);
                        break;
                    case 7: {
                        m = D_0023A360;
                        m += b[2] - 1;
                        D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                        if (func_001C8838(b[2] - 1, w[0]) == 1) {
                            func_001C8998(m, -1, w[0], 1);
                        }
                        break;
                    }
                }
                break;
            }
            case 0x10:
                b[0] = *(D_00236E24++);
                D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                D_00236E24 = MsgReadU16(D_00236E24, &w[1]);
                D_00236E24 = MsgReadU16(D_00236E24, &w[2]);
                if (b[0] == 0) {
                func_001956E8(0xFF);
                if (w[0] != 0) {
                    OccMapJumpRequest(D_00236E12 + w[0], w[1], w[2]);
                } else {
                    OccMapJumpRequest(0, w[1], w[2]);
                }
            }
                break;
            case 0x11:
                b[0] = *(D_00236E24++);
                D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                switch (b[0]) {
                case 0:
                    SaveCountTest(w[0]);
                    break;
                case 1:
                    SaveCountAdd(w[0]);
                    break;
                case 2:
                    break;
                case 3:
                    SaveCountRemove(w[0]);
                    break;
            }
                break;
            case 0x12:
                b[0] = *(D_00236E24++);
                break;
            case 0x13:
                b[0] = *(D_00236E24++);
                D_00236E24 = MsgReadU32(D_00236E24, value);
                switch (b[0]) {
                case 0:
                    SaveWordToVar();
                    break;
                case 1:
                    func_001925E8(value[0]);
                    break;
                case 2:
                    func_00192600(value[0]);
                    break;
            }
                break;
            case 0x14:
                b[0] = *(D_00236E24++);
                b[1] = *(D_00236E24++);
                D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                b[2] = *(D_00236E24++);
                switch (b[1]) {
                case 0:
                    MsgPlayChannelSound(b[0], w[0], b[2]);
                    break;
                case 1:
                    D_00236D28[b[0]].handle = ((s32 (*)(u16)) SndAlloc)(w[0]);
                    if (D_00236D28[b[0]].handle < 0) {
                    D_00236E24 -= 6;
                    return;
                }
                    D_00236E8F = 1;
                    D_00236E90 = D_00236D28[b[0]].handle;
                    return;
                case 2:
                    (*((s32 (**)(s32, SdStatus *)) 0x10222C))(D_00236D28[b[0]].handle, &status);
                    if (status.state == 1) {
                    D_00236E8F = 1;
                    D_00236E24 -= 6;
                    D_00236E90 = D_00236D28[b[0]].handle;
                    return;
                }
                    if (D_00236D28[b[0]].sound != w[0]) {
                    if (status.state == 2) {
                        D_00236D28[b[0]].sound = w[0];
                        ((void (*)(s32, u16)) SndPlay)(D_00236D28[b[0]].handle, w[0]);
                        SndSetVolume(D_00236D28[b[0]].handle, b[2], 0);
                    }
                } else
                    if (D_00236CC0.id == 0x1000) {
                    SndSetVolume(D_00236D28[b[0]].handle, b[2], 0xF5);
                } else {
                    SndSetVolume(D_00236D28[b[0]].handle, b[2], 0);
                }
                    D_00236E8F = 0;
                    break;
                case 3:
                    if (D_00236D28[b[0]].handle != (-1)) {
                    SndFree(D_00236D28[b[0]].handle);
                    D_00236D28[b[0]].handle = -1;
                    D_00236D28[b[0]].sound = -1;
                    return;
                }
                    break;
                case 4:
                    D_00236E8F = 1;
                    D_00236E90 = D_00236D28[b[0]].handle;
                    return;
            }
                break;
            case 0x15:
                b[0] = *(D_00236E24++);
                b[1] = *(D_00236E24++);
                b[2] = *(D_00236E24++);
                b[3] = *(D_00236E24++);
                switch (b[0]) {
                case 0:
                    if (D_00236D28[b[1]].handle != (-1)) {
                    SndSetVolume(D_00236D28[b[1]].handle, b[2], b[3]);
                }
                    break;
                case 1:
                    func_0019DE98(b[1], b[2], b[3]);
                    break;
                case 2:
                    func_0019E508(b[1], b[2] & 1);
                    break;
            }
                break;
            case 0x16:
                b[0] = *(D_00236E24++);
                switch (b[0]) {
                case 0x00:
                    D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                    b[1] = w[0];
                    ScriptVarWrite(0, 0x11C, b[1]);
                    (*((void *(**)(void *, s32, s32)) 0x10199C))(D_00236E3C, 0, 0x1000);
                {
                    u8 *p = D_00236E3C;
                    D_0023A3B4 = p;
                    p += 0x400;
                    D_0023A3B8 = p;
                    p += 0x18;
                    D_0023A3BC = p;
                    p += 0x90;
                    D_0023A3C0 = p;
                    p += 0x18;
                    D_0023A3C4 = (s32 *) p;
                }
                    (*((void *(**)(void *, void *, s32)) 0x1019A0))(D_0023A3B4, D_0023A358->vars, 0x400);
                    (*((void *(**)(void *, void *, s32)) 0x1019A0))(D_0023A3B8, D_0023A380 + ((b[1] * 0x18) + 0xA8), 0x18);
                    (*((void *(**)(void *, void *, s32)) 0x1019A0))(D_0023A3BC, D_0023A374 + 0x1F8, 0x90);
                    (*((void *(**)(void *, void *, s32)) 0x1019A0))(D_0023A3C0, D_0023A378 + 0xD8, 0x18);
                    D_0023A3C4[0] = D_0023A358->unk4;
                    D_0023A3C4[1] = D_0023A358->unk8;
                    D_0023A3C4[2] = D_0023A358->unkC;
                    for (i = 0; i < 0x400; i++) {
                    D_0023A358->vars[i] = 0;
                }
                    D_0023A358->vars[0x3B] = 1;
                    D_0023A358->vars[0x2C4] = 1;
                    EvtScnrFlagSet(0x8DD, 0);
                    EvtScnrFlagSet(0x8DF, 1);
                    D_0023A358->unk4 = 0;
                    D_0023A358->unk8 = 2000;
                    D_0023A358->unkC = 2000;
                    D_00236DC8.mode = 0;
                    D_00236DC8.time = 0;
                    D_00236DC8.blend = D_00236DC8.amount = 0.0f;
                    D_00236DC8.to[0] = D_00236DC8.from[0] = 320.0f;
                    D_00236DC8.to[1] = D_00236DC8.from[1] = 240.0f;
                    D_00236DC8.to[2] = D_00236DC8.from[2] = 600.0f;
                    D_00236DC8.to[3] = D_00236DC8.from[3] = 600.0f;
                    break;
                case 0x01:
                    D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                    D_002397EC = w[0];
                    if (gFieldMenuOpen == 0) {
                    gFieldMenuOpen = 1;
                    func_001A3E50(1);
                }
                    for (i = 0; i < 8; i++) {
                    D_002381D0[i].id = 0xFFFF;
                    D_002381D0[i].unk8 = -1;
                    D_002381D0[i].unkC = -1;
                }
                    for (i = 0; i < 4; i++) {
                    D_00236DB8.unk6[i] = -1;
                    D_00236DB8.unkA[i] = -1;
                }
                    EvtScnrFlagSet(0x8DD, 0);
                    break;
                case 0x02: {
                    b[0] = ScriptVarRead(0, 0x11C);
                    (*((void *(**)(void *, void *, s32)) 0x1019A0))(D_0023A358->vars, D_0023A3B4, 0x400);
                    (*((void *(**)(void *, void *, s32)) 0x1019A0))(D_0023A380 + ((b[0] * 0x18) + 0xA8), D_0023A3B8, 0x18);
                    (*((void *(**)(void *, void *, s32)) 0x1019A0))(D_0023A374 + 0x1F8, D_0023A3BC, 0x90);
                    (*((void *(**)(void *, void *, s32)) 0x1019A0))(D_0023A378 + 0xD8, D_0023A3C0, 0x18);
                    D_0023A358->unk4 = D_0023A3C4[0];
                    D_0023A358->unk8 = D_0023A3C4[1];
                    D_0023A358->unkC = D_0023A3C4[2];
                    m = &D_0023A360[b[0] + 6];
                    for (i = 0; i < 6; i++) {
                        m->unk4D[i] = 0;
                        m->unk53[i] = 0;
                    }
                    EvtScnrFlagSet(0x8DF, 0);
                    func_001A1E50(0x10);
                    func_001A2628();
                    ScriptVarWrite(0, 0x11C, 0);
                    break;
                }
                case 0x03:
                    func_001A3E50(1);
                    gFieldMenuOpen = 3;
                    D_00239834->held = 0;
                    D_00239834->pressed = 0;
                    EvtScnrFlagSet(0x8DE, 0);
                    EvtScnrFlagSet(0x8DD, 0);
                    break;
                case 0x10:
                    b[1] = *(D_00236E24++);
                    D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                    D_00236E24 = MsgReadU16(D_00236E24, &w[1]);
                    D_00236E24 = MsgReadU16(D_00236E24, &w[2]);
                    b[3] = *(D_00236E24++);
                    if (b[1] < 8) {
                    D_002381D0[b[1]].id = w[0];
                    D_002381D0[b[1]].unk2 = w[1];
                    D_002381D0[b[1]].unk4 = w[2];
                    D_002381D0[b[1]].unk6 = b[3];
                    D_002381D0[b[1]].state = 0;
                }
                    break;
                case 0x11:
                    b[1] = *(D_00236E24++);
                    if (b[1] < 8) {
                    D_002381D0[b[1]].state = 0;
                }
                    break;
                case 0x12:
                    b[1] = *(D_00236E24++);
                    if (b[1] < 8) {
                    D_002381D0[b[1]].state = -1;
                }
                    break;
                case 0x13:
                    b[1] = *(D_00236E24++);
                    if (b[1] < 8) {
                    D_002381D0[b[1]].unk8 = -1;
                    D_002381D0[b[1]].id = 0xFFFF;
                    D_002381D0[b[1]].unkC = -1;
                    D_002381D0[b[1]].state = -1;
                }
                    break;
                case 0x14:
                    b[1] = *(D_00236E24++);
                    b[2] = *(D_00236E24++);
                    D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                    if (b[1] < 8) {
                    D_002381D0[b[1]].unk8 = b[2];
                    D_002381D0[b[1]].unkA = w[0];
                }
                    break;
                case 0x15:
                    b[1] = *(D_00236E24++);
                    b[2] = *(D_00236E24++);
                    D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                    D_00236E24 = MsgReadU16(D_00236E24, &w[1]);
                    if (b[1] < 8) {
                    D_002381D0[b[1]].unkC = b[2];
                    D_002381D0[b[1]].unkE = w[0];
                    D_002381D0[b[1]].unk10 = w[1];
                }
                    break;
                case 0x20:
                case 0x21:
                    D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                    D_00236E24 = MsgReadU16(D_00236E24, &w[1]);
                    if (b[0] == 0x20) {
                    EvtScnrFlagSet(0x8DE, 1);
                    D_00236DB8.unk0 |= w[0];
                    D_00236DB8.unk2 |= w[1];
                } else {
                    D_00236DB8.unk0 &= ~w[0];
                    D_00236DB8.unk2 &= ~w[1];
                    if ((D_00236DB8.unk0 == 0) && (D_00236DB8.unk2 == 0)) {
                        EvtScnrFlagSet(0x8DE, 0);
                    }
                }
                    break;
                case 0x22:
                    D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                    b[1] = *(D_00236E24++);
                    b[2] = *(D_00236E24++);
                    D_00236DB8.unk4 = w[0];
                    for (i = 0; i < 4; i++) {
                        if (D_00236DB8.unk6[i] == (-1)) {
                            D_00236DB8.unk6[i] = b[1];
                            D_00236DB8.unkA[i] = b[2];
                            break;
                        }
                    }
                    EvtScnrFlagSet(0x8DD, 1);
                    break;
            }
                break;
            case 0x18:
                b[0] = *(D_00236E24++);
                b[1] = *(D_00236E24++);
                MsgPortraitSet(b[1], b[0]);
                break;
            case 0x1D:
                b[0] = *(D_00236E24++);
                if (b[0] == 0xFF) {
                b[1] = (*(D_00236E24++)) + 1;
                D_00236EA0 = (u8) (b[1] - 1);
                return;
            }
                D_00236E24 = MsgReadU16(D_00236E24, &w[0]);
                if (D_00236D28[b[0]].handle != (-1)) {
                (*((s32 (**)(s32, SdStatus *)) 0x10222C))(D_00236D28[b[0]].handle, &stream);
                if (EvtScnrFlagGet(0x8CA)) {
                    if (((f32) (stream.position * 1.2)) < w[0]) {
                        if (stream.state != 0) {
                            D_00236E24 -= 4;
                        }
                    }
                } else {
                    if (stream.position < w[0]) {
                        if (stream.state != 0) {
                            D_00236E24 -= 4;
                        }
                    }
                }
                return;
            }
                break;
            case 0x17:
                b[0] = *(D_00236E24++);
                func_0019EAD8(0);
                if (b[0] != 0x80) {
                func_0019EB10(0);
                func_0019EB10(1);
                if (!EvtScnrFlagGet(0x8DF)) {
                    func_0019EB10(2);
                    func_0019EB10(3);
                }
            }
                if (b[0] == 1) {
                EvtMsgTileGridClear();
                func_001A08A8(D_00236E78, 0, 0x10000);
            } else
                if (b[0] != 0x20) {
                EvtMsgTileGridClear();
                func_001A08A8(D_00236E78, 0, 0x20000);
            }
                if (b[0] == 0) {
                MsgPageEnd();
            } else
                if (b[0] == 0x20) {
            } else
                if (b[0] == 0x40) {
                MsgChoiceBegin();
            } else
                if (b[0] == 0x80) {
                MsgSystemBox();
            } else
                if (D_00236E09 != 0xFF) {
                MsgNextSpeaker(b[0]);
            }
                if (b[0] != 0x20) {
                D_00236E09 = b[0];
            }
            default:
                D_0023A358->unk22 |= 0x80;
                MsgSkipPage(0x10);
                return;
        }
    } while (!D_00236DFC);
    (*((s32 (**)(s32)) 0x1017F8))((*((s32 (**)(s32, s32)) 0x1017FC))(thread, (*((s32 (**)(void)) 0x101828))()));
}
