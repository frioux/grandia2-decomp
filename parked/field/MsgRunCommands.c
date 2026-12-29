/* PARKED at score 1915 (7036 bytes, as the disc). The dispatch, frame and every
 * case are in place. What differs: the register of the loop's last test of
 * gMsgScriptDone (48 places, t0 for v0) and of a few HIGH/address reloads before it
 * (the reload registers go round in order, so one cause); in case 0x06 the
 * byte is read into a2 and copied to a1; register numbering where 0x16 sub 2
 * restores the saved words and in the picture subcodes.
 *
 * From cc1's dumps (-dg -dG -dL): where registers differ, the disc loads the
 * %hi of gMembers (0x0E, 0x0F sub 7, 0x16 sub 2) with reload registers (a3,
 * t1) and ours with local-alloc's v0/a1. So in the original that %hi was
 * probably one global pseudo that got no register; what made it one is not
 * found (a second read on one path does not). Also tried: every main loop
 * form, constant-address and array declarations of gMembers, and nosched. */
#include "common.h"
#include "slots.h"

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
extern MsgState gMsgState;
extern MsgWindow gMsgWindow;
extern MsgChannel gMsgChannels[11];
extern MsgBox gMsgBoxes[2];
extern MsgPortrait gMsgPortraits[3];

s32 EvtScnrFlagGet(s32 flag);
SndManager *SndGetManager(void);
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
extern u8 *gMsgCursor;
extern u8 gMsgScriptDone;
extern u8 gEvtScnrCondition;
extern u8 gMsgBoxKind;
extern u16 gMsgActorBank;
extern s32 gTextWork;
extern u8 gMsgSoundWait;
extern u16 gMsgSoundWaitHandle;
extern f32 gMsgScriptWait;
extern MsgCamera gMsgTransition;
extern MsgMarks gMenuTutorialAllowed;
extern MsgShopArgs gPartyPickState;
extern s32 gSaveCardPort;
extern MsgPicture gMenuTutorialArrows[8];
extern u8 gFieldMenuOpen;
extern u8 gFieldShopOpen;
extern u16 gMenuPage;
extern u8 gFieldExit;
extern s32 gShopScreen;
extern FieldPad *gFieldPad;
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
extern SaveData *gSaveData;
extern Member *gMembers;
extern u8 *gSkillBookTable;
extern u8 *gSetSkillBookTable;
extern u8 *gMemberSkillTable;
extern u8 *gPartyInitBuffer;
extern u8 *D_0023A3B4;
extern u8 *D_0023A3B8;
extern u8 *D_0023A3BC;
extern u8 *D_0023A3C0;
extern s32 *D_0023A3C4;

void MsgClose(void);
u8 *EvtScnrOpJump(u8 *p);
u8 *EvtScnrReadU16(u8 *p, u16 *value);
u8 *EvtScnrReadU32(u8 *p, u32 *value);
void MsgNextSpeaker(u8 kind);
void MsgPlayChannelSound(s32 channel, s16 sound, s32 volume);
void MsgPortraitSet(u8 face, u8 side);
void MsgCodeWinNotice(void);
void SaveItemAdd(s16 index);
void SaveItemRemove(s16 index);
void SaveItemTest(s16 index);
void SaveGoldToVar(void);
u8 *EvtScnrOpFlag(u8 *p);
u32 ScriptVarRead(u8 width, u16 offset);
void ScriptVarWrite(u8 width, u16 offset, u32 value);
void ScriptVarClear(s8 arg);
u8 *EvtScnrOpVar(u8 *p, s32 width);
void EvtScnrFlagSet(s32 flag, s32 value);
void SaveGoldAdd(s32 arg);
void SaveGoldSub(s32 arg);
void MsgChoiceBegin(void);
void MsgPageEnd(void);
void MsgTextClear(s32 arg);
void MsgSkipPage(s32 arg);
void PartyPickOpen(MsgShopArgs *args);
void PartyPickClose(MsgShopArgs *args);
void SndSetBankVolume(u8 a, u8 b, u8 c);
void SndSetLoop(u8 a, s32 b);
void TextClear(s32 arg);
void TextUpload(s32 arg);
void TextFill(s32 a, s32 b, s32 c);
void MenuFreeTextures(s32 arg);
void MenuSetupStatusLabels(void);
void MenuScreenFade(s32 a);
void FieldCompassSetPlace(s32 arg);
void FieldPlaceToScriptVar(void);
void EvtMsgTileGridClear(void);
s32 ItemCanMemberUse(s32 member, u16 arg);
void MemberUnequipSlots(u8 a, s32 member);
void MemberEquip(Member *m, s32 a, u16 b, s32 c);
void MemberRecalcStats(Member *m, s32 a, s32 b, s32 c, s32 d);
void ChrTenantSetArea(s32 a, u8 b);
s32 ChrTenantFindById(u8 a);
s32 ChrTenantFindByMessage(u16 a, u8 b);
u8 *OccFindById(s32 id);
void OccWakeById(s16 id);
void OccMapJumpRequest(s32 id, u16 a, u16 b);
s8 *OccsFindById(s32 id);
void OccsWakeById(s16 id);
void FldMoveCmdGlobalAdd11(s32 a, s32 b);
void FldMoveCmdGlobalAdd12(s32 a, f32 b);
s32 FieldBattleStart(s32 arg);
void SaveScreenOpen(s32 arg);
void SaveScreenOpenWithCard(s32 arg);
void CamScrStart(s32 arg);
void FieldPartyModelAdd(u8 member);
void FieldPartyModelAddDeferred(u8 member);
void PartySwapMember(u8 member, u8 arg);
void PartyAddMember(u8 member);
void FieldPartyRemove(u8 member);

void MsgRunCommands(void) {
    u8 b[16];
    u16 w[8];
    u32 value[0x4C];
    SdStatus status;
    Member record;
    SdStatus stream;
    s32 thread;
    Member *m;
    MsgCamera *camera = &gMsgTransition;
    s32 i;
    thread = syTmrGetCount();
    gEvtScnrCondition = 1;
    do {
        switch (*(gMsgCursor++)) {
            case 0x03: {
                u8 *p = gMsgCursor;
                u8 *next;
                u32 op;
                u32 flag;
                b[0] = *p;
                op = (b[0] & 0xF0) >> 4;
                if (op < 4) {
                    next = EvtScnrOpJump(p);
                    gMsgCursor = next;
                    if (p < next) {
                        break;
                    }
                    return;
                } else
                    if (op == 4) {
                    gMsgCursor = p + 1;
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                    flag = w[0] >> 13;
                    w[1] = w[0] & 0x1FFF;
                    b[1] = flag;
                    if (flag != 0) {
                        if (EvtScnrFlagGet(w[1]) == 0) {
                            gMsgCursor -= 4;
                            return;
                        }
                    } else
                        if (EvtScnrFlagGet(w[1]) != 0) {
                        gMsgCursor -= 4;
                        return;
                    }
                } else
                    if (op == 5) {
                    u32 n;
                    gMsgCursor = p + 1;
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                    n = w[0];
                    if (n != 0) {
                        n = syRand() % w[0];
                    }
                    w[1] = n;
                    ScriptVarWrite(2, 0x120, w[1]);
                }
                break;
            }
            case 0x04:
                gMsgActorBank = (*(gMsgCursor++)) << 8;
                break;
            case 0x05:
                b[0] = *(gMsgCursor++);
                b[1] = *(gMsgCursor++);
                switch (b[0]) {
                case 0:
                    OccWakeById(gMsgActorBank + b[1]);
                    return;
                case 1:
                    OccsWakeById(gMsgActorBank + b[1]);
                    return;
                case 2: {
                    u8 *actor = OccFindById(gMsgActorBank + b[1]);
                    if ((actor != ((void *) 0)) && ((*((u16 *) (actor + 0x16))) & 0x10)) {
                        gMsgCursor -= 3;
                        return;
                    }
                    break;
                }
                case 3: {
                    s8 *busy = OccsFindById(gMsgActorBank + b[1]);
                    if ((busy != ((void *) 0)) && ((*busy) != 0)) {
                        gMsgCursor -= 3;
                        return;
                    }
                    break;
                }
            }
                break;
            case 0x06: {
                s32 found;
                gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                {
                    u8 c = *(gMsgCursor++);
                    b[0] = c;
                    found = ChrTenantFindByMessage(w[0], c);
                }
                if (found != 0) {
                    ChrTenantSetArea(found, b[0]);
                }
                break;
            }
            case 0x07:
                b[0] = *(gMsgCursor++);
                switch (b[0]) {
                case 0:
                    SaveScreenOpen(gSaveCardPort);
                    gMsgCursor += 4;
                    MsgClose();
                    return;
                case 1:
                    SaveScreenOpenWithCard(gSaveCardPort);
                    gMsgCursor += 4;
                    MsgClose();
                    return;
                case 2:
                    gFieldShopOpen = 1;
                    gShopScreen = -1;
                    gMsgCursor += 4;
                    MenuScreenFade(1);
                    return;
                case 3:
                    gPartyPickState.unk4 = *(gMsgCursor++);
                    gPartyPickState.unk8 = *(gMsgCursor++);
                    gPartyPickState.unkC = *(gMsgCursor++);
                    gPartyPickState.unk10 = *(gMsgCursor++);
                    PartyPickOpen(&gPartyPickState);
                    return;
                case 4:
                    PartyPickClose(&gPartyPickState);
                    gMsgCursor += 4;
                    return;
                case 5:
                    b[1] = *(gMsgCursor++);
                    b[2] = *(gMsgCursor++);
                    ScriptVarWrite(0, 0x120, b[1]);
                    FieldBattleStart(ChrTenantFindById(b[2]));
                    gMsgCursor += 2;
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
                gMsgCursor = EvtScnrOpVar(gMsgCursor, 0);
                break;
            case 0x09:
                gMsgCursor = EvtScnrOpVar(gMsgCursor, 1);
                break;
            case 0x0A:
                gMsgCursor = EvtScnrOpVar(gMsgCursor, 2);
                break;
            case 0x0B:
                gMsgCursor = EvtScnrOpFlag(gMsgCursor);
                break;
            case 0x0C:
                b[0] = *(gMsgCursor++);
                ScriptVarClear(b[0]);
                break;
            case 0x0D:
                b[0] = *(gMsgCursor++);
                if (b[0] < 2) {
                f32 s;
                camera->amount = ((camera->amount - camera->blend) * (camera->time * 0.0625f)) + camera->blend;
                s = (njCos(camera->time << 11) + 1.0f) * 0.5f;
                camera->from[0] = ((camera->to[0] - camera->from[0]) * s) + camera->from[0];
                camera->from[1] = ((camera->to[1] - camera->from[1]) * s) + camera->from[1];
                camera->from[2] = ((camera->to[2] - camera->from[2]) * s) + camera->from[2];
                camera->from[3] = ((camera->to[3] - camera->from[3]) * s) + camera->from[3];
            }
                if (b[0] == 0) {
                gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[1]);
                gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[2]);
                gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[3]);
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
                b[1] = *(gMsgCursor++);
                CamScrStart(b[1]);
            } else
                if (b[0] == 3) {
                b[1] = *(gMsgCursor++);
                FieldCompassSetPlace(b[1]);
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
                FieldPlaceToScriptVar();
            }
                break;
            case 0x0E: {
                b[0] = *(gMsgCursor++);
                if (b[0] == 5) {
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                } else
                    if (b[0] == 6) {
                    b[1] = *(gMsgCursor++);
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                } else {
                    gMsgCursor += 2;
                }
                for (i = 0, m = gMembers; i < 7; i++, m++) {
                    (*((void *(**)(void *, void *, s32)) memcpySlot))(&record, m, sizeof(Member));
                    MemberRecalcStats(&record, 0, 0, 0, 3);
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
                b[3] = *(gMsgCursor++);
                b[0] = (b[3] & 0xE0) >> 5;
                b[1] = (b[3] & 0x18) >> 3;
                b[2] = b[3] & 7;
                switch (b[0]) {
                    case 0:
                        FieldPartyRemove(b[2]);
                    case 5:
                    case 6:
                        MemberUnequipSlots(b[1], b[2] - 1);
                        break;
                    case 1:
                        PartyAddMember(b[2]);
                        break;
                    case 2:
                        FieldPartyModelAdd(b[2]);
                        break;
                    case 3:
                        b[4] = *(gMsgCursor++);
                        PartySwapMember(b[2], b[4]);
                        break;
                    case 4:
                        FieldPartyModelAddDeferred(b[2]);
                        break;
                    case 7: {
                        m = gMembers;
                        m += b[2] - 1;
                        gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                        if (ItemCanMemberUse(b[2] - 1, w[0]) == 1) {
                            MemberEquip(m, -1, w[0], 1);
                        }
                        break;
                    }
                }
                break;
            }
            case 0x10:
                b[0] = *(gMsgCursor++);
                gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[1]);
                gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[2]);
                if (b[0] == 0) {
                MsgTextClear(0xFF);
                if (w[0] != 0) {
                    OccMapJumpRequest(gMsgActorBank + w[0], w[1], w[2]);
                } else {
                    OccMapJumpRequest(0, w[1], w[2]);
                }
            }
                break;
            case 0x11:
                b[0] = *(gMsgCursor++);
                gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                switch (b[0]) {
                case 0:
                    SaveItemTest(w[0]);
                    break;
                case 1:
                    SaveItemAdd(w[0]);
                    break;
                case 2:
                    break;
                case 3:
                    SaveItemRemove(w[0]);
                    break;
            }
                break;
            case 0x12:
                b[0] = *(gMsgCursor++);
                break;
            case 0x13:
                b[0] = *(gMsgCursor++);
                gMsgCursor = EvtScnrReadU32(gMsgCursor, value);
                switch (b[0]) {
                case 0:
                    SaveGoldToVar();
                    break;
                case 1:
                    SaveGoldAdd(value[0]);
                    break;
                case 2:
                    SaveGoldSub(value[0]);
                    break;
            }
                break;
            case 0x14:
                b[0] = *(gMsgCursor++);
                b[1] = *(gMsgCursor++);
                gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                b[2] = *(gMsgCursor++);
                switch (b[1]) {
                case 0:
                    MsgPlayChannelSound(b[0], w[0], b[2]);
                    break;
                case 1:
                    gMsgChannels[b[0]].handle = ((s32 (*)(u16)) SndAlloc)(w[0]);
                    if (gMsgChannels[b[0]].handle < 0) {
                    gMsgCursor -= 6;
                    return;
                }
                    gMsgSoundWait = 1;
                    gMsgSoundWaitHandle = gMsgChannels[b[0]].handle;
                    return;
                case 2:
                    sdGetStatus(gMsgChannels[b[0]].handle, &status);
                    if (status.state == 1) {
                    gMsgSoundWait = 1;
                    gMsgCursor -= 6;
                    gMsgSoundWaitHandle = gMsgChannels[b[0]].handle;
                    return;
                }
                    if (gMsgChannels[b[0]].sound != w[0]) {
                    if (status.state == 2) {
                        gMsgChannels[b[0]].sound = w[0];
                        ((void (*)(s32, u16)) SndPlay)(gMsgChannels[b[0]].handle, w[0]);
                        SndSetVolume(gMsgChannels[b[0]].handle, b[2], 0);
                    }
                } else
                    if (gMsgState.id == 0x1000) {
                    SndSetVolume(gMsgChannels[b[0]].handle, b[2], 0xF5);
                } else {
                    SndSetVolume(gMsgChannels[b[0]].handle, b[2], 0);
                }
                    gMsgSoundWait = 0;
                    break;
                case 3:
                    if (gMsgChannels[b[0]].handle != (-1)) {
                    SndFree(gMsgChannels[b[0]].handle);
                    gMsgChannels[b[0]].handle = -1;
                    gMsgChannels[b[0]].sound = -1;
                    return;
                }
                    break;
                case 4:
                    gMsgSoundWait = 1;
                    gMsgSoundWaitHandle = gMsgChannels[b[0]].handle;
                    return;
            }
                break;
            case 0x15:
                b[0] = *(gMsgCursor++);
                b[1] = *(gMsgCursor++);
                b[2] = *(gMsgCursor++);
                b[3] = *(gMsgCursor++);
                switch (b[0]) {
                case 0:
                    if (gMsgChannels[b[1]].handle != (-1)) {
                    SndSetVolume(gMsgChannels[b[1]].handle, b[2], b[3]);
                }
                    break;
                case 1:
                    SndSetBankVolume(b[1], b[2], b[3]);
                    break;
                case 2:
                    SndSetLoop(b[1], b[2] & 1);
                    break;
            }
                break;
            case 0x16:
                b[0] = *(gMsgCursor++);
                switch (b[0]) {
                case 0x00:
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                    b[1] = w[0];
                    ScriptVarWrite(0, 0x11C, b[1]);
                    (*((void *(**)(void *, s32, s32)) memsetSlot))(gPartyInitBuffer, 0, 0x1000);
                {
                    u8 *p = gPartyInitBuffer;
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
                    (*((void *(**)(void *, void *, s32)) memcpySlot))(D_0023A3B4, gSaveData->vars, 0x400);
                    (*((void *(**)(void *, void *, s32)) memcpySlot))(D_0023A3B8, gMemberSkillTable + ((b[1] * 0x18) + 0xA8), 0x18);
                    (*((void *(**)(void *, void *, s32)) memcpySlot))(D_0023A3BC, gSkillBookTable + 0x1F8, 0x90);
                    (*((void *(**)(void *, void *, s32)) memcpySlot))(D_0023A3C0, gSetSkillBookTable + 0xD8, 0x18);
                    D_0023A3C4[0] = gSaveData->unk4;
                    D_0023A3C4[1] = gSaveData->unk8;
                    D_0023A3C4[2] = gSaveData->unkC;
                    for (i = 0; i < 0x400; i++) {
                    gSaveData->vars[i] = 0;
                }
                    gSaveData->vars[0x3B] = 1;
                    gSaveData->vars[0x2C4] = 1;
                    EvtScnrFlagSet(0x8DD, 0);
                    EvtScnrFlagSet(0x8DF, 1);
                    gSaveData->unk4 = 0;
                    gSaveData->unk8 = 2000;
                    gSaveData->unkC = 2000;
                    gMsgTransition.mode = 0;
                    gMsgTransition.time = 0;
                    gMsgTransition.blend = gMsgTransition.amount = 0.0f;
                    gMsgTransition.to[0] = gMsgTransition.from[0] = 320.0f;
                    gMsgTransition.to[1] = gMsgTransition.from[1] = 240.0f;
                    gMsgTransition.to[2] = gMsgTransition.from[2] = 600.0f;
                    gMsgTransition.to[3] = gMsgTransition.from[3] = 600.0f;
                    break;
                case 0x01:
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                    gMenuPage = w[0];
                    if (gFieldMenuOpen == 0) {
                    gFieldMenuOpen = 1;
                    MenuScreenFade(1);
                }
                    for (i = 0; i < 8; i++) {
                    gMenuTutorialArrows[i].id = 0xFFFF;
                    gMenuTutorialArrows[i].unk8 = -1;
                    gMenuTutorialArrows[i].unkC = -1;
                }
                    for (i = 0; i < 4; i++) {
                    gMenuTutorialAllowed.unk6[i] = -1;
                    gMenuTutorialAllowed.unkA[i] = -1;
                }
                    EvtScnrFlagSet(0x8DD, 0);
                    break;
                case 0x02: {
                    b[0] = ScriptVarRead(0, 0x11C);
                    (*((void *(**)(void *, void *, s32)) memcpySlot))(gSaveData->vars, D_0023A3B4, 0x400);
                    (*((void *(**)(void *, void *, s32)) memcpySlot))(gMemberSkillTable + ((b[0] * 0x18) + 0xA8), D_0023A3B8, 0x18);
                    (*((void *(**)(void *, void *, s32)) memcpySlot))(gSkillBookTable + 0x1F8, D_0023A3BC, 0x90);
                    (*((void *(**)(void *, void *, s32)) memcpySlot))(gSetSkillBookTable + 0xD8, D_0023A3C0, 0x18);
                    gSaveData->unk4 = D_0023A3C4[0];
                    gSaveData->unk8 = D_0023A3C4[1];
                    gSaveData->unkC = D_0023A3C4[2];
                    m = &gMembers[b[0] + 6];
                    for (i = 0; i < 6; i++) {
                        m->unk4D[i] = 0;
                        m->unk53[i] = 0;
                    }
                    EvtScnrFlagSet(0x8DF, 0);
                    MenuFreeTextures(0x10);
                    MenuSetupStatusLabels();
                    ScriptVarWrite(0, 0x11C, 0);
                    break;
                }
                case 0x03:
                    MenuScreenFade(1);
                    gFieldMenuOpen = 3;
                    gFieldPad->held = 0;
                    gFieldPad->pressed = 0;
                    EvtScnrFlagSet(0x8DE, 0);
                    EvtScnrFlagSet(0x8DD, 0);
                    break;
                case 0x10:
                    b[1] = *(gMsgCursor++);
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[1]);
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[2]);
                    b[3] = *(gMsgCursor++);
                    if (b[1] < 8) {
                    gMenuTutorialArrows[b[1]].id = w[0];
                    gMenuTutorialArrows[b[1]].unk2 = w[1];
                    gMenuTutorialArrows[b[1]].unk4 = w[2];
                    gMenuTutorialArrows[b[1]].unk6 = b[3];
                    gMenuTutorialArrows[b[1]].state = 0;
                }
                    break;
                case 0x11:
                    b[1] = *(gMsgCursor++);
                    if (b[1] < 8) {
                    gMenuTutorialArrows[b[1]].state = 0;
                }
                    break;
                case 0x12:
                    b[1] = *(gMsgCursor++);
                    if (b[1] < 8) {
                    gMenuTutorialArrows[b[1]].state = -1;
                }
                    break;
                case 0x13:
                    b[1] = *(gMsgCursor++);
                    if (b[1] < 8) {
                    gMenuTutorialArrows[b[1]].unk8 = -1;
                    gMenuTutorialArrows[b[1]].id = 0xFFFF;
                    gMenuTutorialArrows[b[1]].unkC = -1;
                    gMenuTutorialArrows[b[1]].state = -1;
                }
                    break;
                case 0x14:
                    b[1] = *(gMsgCursor++);
                    b[2] = *(gMsgCursor++);
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                    if (b[1] < 8) {
                    gMenuTutorialArrows[b[1]].unk8 = b[2];
                    gMenuTutorialArrows[b[1]].unkA = w[0];
                }
                    break;
                case 0x15:
                    b[1] = *(gMsgCursor++);
                    b[2] = *(gMsgCursor++);
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[1]);
                    if (b[1] < 8) {
                    gMenuTutorialArrows[b[1]].unkC = b[2];
                    gMenuTutorialArrows[b[1]].unkE = w[0];
                    gMenuTutorialArrows[b[1]].unk10 = w[1];
                }
                    break;
                case 0x20:
                case 0x21:
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[1]);
                    if (b[0] == 0x20) {
                    EvtScnrFlagSet(0x8DE, 1);
                    gMenuTutorialAllowed.unk0 |= w[0];
                    gMenuTutorialAllowed.unk2 |= w[1];
                } else {
                    gMenuTutorialAllowed.unk0 &= ~w[0];
                    gMenuTutorialAllowed.unk2 &= ~w[1];
                    if ((gMenuTutorialAllowed.unk0 == 0) && (gMenuTutorialAllowed.unk2 == 0)) {
                        EvtScnrFlagSet(0x8DE, 0);
                    }
                }
                    break;
                case 0x22:
                    gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                    b[1] = *(gMsgCursor++);
                    b[2] = *(gMsgCursor++);
                    gMenuTutorialAllowed.unk4 = w[0];
                    for (i = 0; i < 4; i++) {
                        if (gMenuTutorialAllowed.unk6[i] == (-1)) {
                            gMenuTutorialAllowed.unk6[i] = b[1];
                            gMenuTutorialAllowed.unkA[i] = b[2];
                            break;
                        }
                    }
                    EvtScnrFlagSet(0x8DD, 1);
                    break;
            }
                break;
            case 0x18:
                b[0] = *(gMsgCursor++);
                b[1] = *(gMsgCursor++);
                MsgPortraitSet(b[1], b[0]);
                break;
            case 0x1D:
                b[0] = *(gMsgCursor++);
                if (b[0] == 0xFF) {
                b[1] = (*(gMsgCursor++)) + 1;
                gMsgScriptWait = (u8) (b[1] - 1);
                return;
            }
                gMsgCursor = EvtScnrReadU16(gMsgCursor, &w[0]);
                if (gMsgChannels[b[0]].handle != (-1)) {
                sdGetStatus(gMsgChannels[b[0]].handle, &stream);
                if (EvtScnrFlagGet(0x8CA)) {
                    if (((f32) (stream.position * 1.2)) < w[0]) {
                        if (stream.state != 0) {
                            gMsgCursor -= 4;
                        }
                    }
                } else {
                    if (stream.position < w[0]) {
                        if (stream.state != 0) {
                            gMsgCursor -= 4;
                        }
                    }
                }
                return;
            }
                break;
            case 0x17:
                b[0] = *(gMsgCursor++);
                TextClear(0);
                if (b[0] != 0x80) {
                TextUpload(0);
                TextUpload(1);
                if (!EvtScnrFlagGet(0x8DF)) {
                    TextUpload(2);
                    TextUpload(3);
                }
            }
                if (b[0] == 1) {
                EvtMsgTileGridClear();
                TextFill(gTextWork, 0, 0x10000);
            } else
                if (b[0] != 0x20) {
                EvtMsgTileGridClear();
                TextFill(gTextWork, 0, 0x20000);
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
                MsgCodeWinNotice();
            } else
                if (gMsgBoxKind != 0xFF) {
                MsgNextSpeaker(b[0]);
            }
                if (b[0] != 0x20) {
                gMsgBoxKind = b[0];
            }
            default:
                gSaveData->unk22 |= 0x80;
                MsgSkipPage(0x10);
                return;
        }
    } while (!gMsgScriptDone);
    (*((s32 (**)(s32)) syTmrCountToMicroSlot))(syTmrDiffCount(thread, syTmrGetCount()));
}
