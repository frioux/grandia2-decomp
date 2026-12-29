/*
 * Debug pages for the disc, effects, the party, errors and the Ninja
 * library's own menu, and the frame time printout.
 */
#pragma cc 991111-01

#include "common.h"
#include "field_debug.h"
#include "slots.h"
#include "field_party.h"

#define EFFECT_LINES 19

typedef struct  {
    s32 code;
    char *name;
} CodeName;

typedef struct {
    s8 on;
    s8 type;
    s8 subType;
    s8 in; /* 1: a wipe in, 0: out */
    u8 unk4;
    u8 step;
} Wipe;

typedef struct {
    u8 pad0[0x34];
    u32 vuTicks;
    u32 gsTicks;
} DmaTimes;

extern s32 gDebugDriveStatusHistory[];
extern s32 gDebugFileStatHistory[];
extern s32 gDebugSysStat;
extern s32 gDebugReadStat;
extern s32 gDebugReadTransStat;
extern s32 gDebugReadSectors;
extern s32 gDebugReadFileSize;
extern s32 gDebugDiscLoopIndex;
extern CodeName gDebugDriveStatusNames[];
extern CodeName gDebugFileStatNames[];
extern CodeName gDebugTransStatNames[];
extern s32 gFieldVSyncTotal;
extern char *gDebugOffOn[];
extern char *gDebugOutIn[];
extern s32 sEffectCursor;
extern s32 sEffectCursorLine;
extern s32 gBackColor;
extern char gDebugLineCursorMark[]; /* the cursor */
extern s32 gDebugPartyCursor;
extern s32 gDebugPartyMapColl;
extern s32 gDebugPartyCursorLine;
extern s32 gDebugPartyMember;
extern s32 gDebugPartyMemberId;
extern s32 gDebugPartyAddMode;
extern s8 gFieldCollisionMode;
extern u8 gDebugDispFlags;
extern char gDebugCollisionNoneText[];
extern char gDebugPartyAddText[];
extern char gDebugPartyRemoveText[];
extern char *gDebugErrorLines[];
extern s32 gDebugNindowsCursor;
extern s8 gDebugNindowsSwitch;
extern s32 gPerfCorner;   /* corner of the screen */
extern u32 gPerfColors[]; /* colors, good to bad */
extern u32 gPerfFrameTicks;
extern u32 gFieldDrawTime;
extern u32 gFieldUpdateTime;
extern DmaTimes gPerfStats;

extern char *DebugNameOfCode(s32, CodeName *, s32);
Wipe *WipeGet(void);
void FogOn(void);
void FogOff(void);
s32 FogIsOn(void);
void FogSetColor(s32 color);
void FogGetColor(s32 *color);
void FogSetRange(f32 near, f32 nearStep, f32 far, f32 farStep);
void FogGetRange(f32 *near, f32 *nearStep, f32 *far, f32 *farStep);
void FadeSet(s32 color, f32 rate);
void FadeGet(s32 *color, f32 *alpha);
f32 fabsf(f32 x);
void EvtScnrFlagSet(s32 flag, s32 value);
void MapCollSetFlags(s32 on);
void FieldMonsterContactSet(s32 on);
s32 FieldMonsterContactGet(void);
void PartyAddMember(s32 id);
void FieldPartyRemove(s32 id);
extern void NoteLogClear(void);
extern void NoteLogGet(s32, char **);
extern s32 DebugGetMode(void);

void DebugDiscStatusPage(void) {
    s32 status;
    s32 file;
    char *name;
    njPrint(0xA0002, STR_0023CA08);
    status = gdFsGetDrvStat();
    if (gDebugDriveStatusHistory[0] != status) {
        for (gDebugDiscLoopIndex = 3; gDebugDiscLoopIndex >= 0; gDebugDiscLoopIndex--) {
            gDebugDriveStatusHistory[gDebugDiscLoopIndex + 1] = gDebugDriveStatusHistory[gDebugDiscLoopIndex];
        }
        gDebugDriveStatusHistory[0] = status;
    }
    njPrintC(0x20005, STR_0023CA18);
    for (gDebugDiscLoopIndex = 0; gDebugDiscLoopIndex < 5; gDebugDiscLoopIndex++) {
        char *text = DebugNameOfCode(gDebugDriveStatusHistory[gDebugDiscLoopIndex], gDebugDriveStatusNames, 10);

        if (text != 0) {
            njPrintC((((gDebugDiscLoopIndex * 8) + 5) << 16) | 6, text);
        }
    }
    gDebugSysStat = gdFsGetStat(gdFsGetSysHn());
    if (gDebugFileStatHistory[0] != gDebugSysStat) {
        for (gDebugDiscLoopIndex = 3; gDebugDiscLoopIndex >= 0; gDebugDiscLoopIndex--) {
            gDebugFileStatHistory[gDebugDiscLoopIndex + 1] = gDebugFileStatHistory[gDebugDiscLoopIndex];
        }
        gDebugFileStatHistory[0] = gDebugSysStat;
    }
    njPrintC(0x20007, STR_0023CA28);
    for (gDebugDiscLoopIndex = 0; gDebugDiscLoopIndex < 5; gDebugDiscLoopIndex++) {
        char *text = DebugNameOfCode(gDebugFileStatHistory[gDebugDiscLoopIndex], gDebugFileStatNames, 4);

        if (text != 0) {
            njPrintC((((gDebugDiscLoopIndex * 10) + 5) << 16) | 8, text);
        }
    }
    file = gdFsGetReadingFile();
    njPrintC(0x20009, STR_0023CA38);
    if (file != 0) {
        gDebugReadStat = gdFsGetStat(file);
        name = DebugNameOfCode(gDebugReadStat, gDebugFileStatNames, 4);
        if (name != 0) {
            njPrintC(0x140009, name);
        } else {
            njPrintD(0x140009, gDebugReadStat, 4);
        }
        gDebugReadTransStat = gdFsGetTransStat(file);
        gDebugReadSectors = gdFsGetNumRd(file);
        gdFsGetFileSize(file, &gDebugReadFileSize);
        gDebugReadSectors = gdFsGetNumRd(file);
    } else {
        njPrintC(0x140009, STR_0023CA50);
    }
    njPrintC(0x2000A, STR_0023CA58);
    name = DebugNameOfCode(gDebugReadTransStat, gDebugTransStatNames, 4);
    if (name != 0) {
        njPrintC(0x1B000A, name);
    } else {
        njPrintD(0x1B000A, gDebugReadTransStat, 4);
    }
    njPrint(0x2000B, STR_0023CA70, gDebugReadSectors);
    njPrint(0x2000C, STR_0023CA80, gDebugReadFileSize);
    if ((gFieldVSyncTotal % 150) == 0) {
        func_00255678(gFieldVSyncTotal);
    }
}

/* The EFFECT page: fade, background, fog and wipe, one value to a line. */
void DebugEffectPage(void) {
    s32 fadeColor;
    f32 fadeRate;
    f32 fogNear;
    f32 fogNearStep;
    f32 fogFar;
    f32 fogFarStep;
    s32 fogColor;
    Wipe *wipe;
    s32 fadeR;
    s32 fadeG;
    s32 fadeB;
    s32 backR;
    s32 backG;
    s32 backB;
    s32 fogR;
    s32 fogG;
    s32 fogB;
    s32 fog;
    s32 back;

    DebugPrintf(0xA0002, STR_0023CA98);
    wipe = WipeGet();
    FadeGet(&fadeColor, &fadeRate);
    FogGetRange(&fogNear, &fogNearStep, &fogFar, &fogFarStep);
    FogGetColor(&fogColor);
    fogR = (fogColor >> 16) & 0xFF;
    fogG = (fogColor >> 8) & 0xFF;
    fogB = fogColor & 0xFF;
    back = gBackColor;
    backR = (back >> 16) & 0xFF;
    backG = (back >> 8) & 0xFF;
    backB = back & 0xFF;
    fadeR = (fadeColor >> 16) & 0xFF;
    fadeG = (fadeColor >> 8) & 0xFF;
    fadeB = fadeColor & 0xFF;
    fog = FogIsOn();
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            sEffectCursor--;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            sEffectCursor++;
        }
        if (sEffectCursor >= EFFECT_LINES) {
            sEffectCursor = 0;
        }
        if (sEffectCursor < 0) {
            sEffectCursor = EFFECT_LINES - 1;
        }
        switch (sEffectCursor) {
        case 0: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 1;
            if (held & PAD_LEFT) {
                fadeR--;
            }
            if (held & PAD_RIGHT) {
                fadeR++;
            }
            if (fadeR < 0) {
                fadeR = 0;
            }
            if (fadeR > 0xFF) {
                fadeR = 0xFF;
            }
            break;
        }
        case 1: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 2;
            if (held & PAD_LEFT) {
                fadeG--;
            }
            if (held & PAD_RIGHT) {
                fadeG++;
            }
            if (fadeG < 0) {
                fadeG = 0;
            }
            if (fadeG > 0xFF) {
                fadeG = 0xFF;
            }
            break;
        }
        case 2: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 3;
            if (held & PAD_LEFT) {
                fadeB--;
            }
            if (held & PAD_RIGHT) {
                fadeB++;
            }
            if (fadeB < 0) {
                fadeB = 0;
            }
            if (fadeB > 0xFF) {
                fadeB = 0xFF;
            }
            break;
        }
        case 3: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 4;
            if (held & PAD_LEFT) {
                fadeRate -= 0.01f;
            }
            if (held & PAD_RIGHT) {
                fadeRate += 0.01f;
            }
            if (fadeRate < 0.0f) {
                fadeRate = 0.0f;
            }
            if (fadeRate > 1.0f) {
                fadeRate = 1.0f;
            }
            break;
        }
        case 4: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 6;
            if (held & PAD_LEFT) {
                backR--;
            }
            if (held & PAD_RIGHT) {
                backR++;
            }
            if (backR < 0) {
                backR = 0;
            }
            if (backR > 0xFF) {
                backR = 0xFF;
            }
            break;
        }
        case 5: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 7;
            if (held & PAD_LEFT) {
                backG--;
            }
            if (held & PAD_RIGHT) {
                backG++;
            }
            if (backG < 0) {
                backG = 0;
            }
            if (backG > 0xFF) {
                backG = 0xFF;
            }
            break;
        }
        case 6: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 8;
            if (held & PAD_LEFT) {
                backB--;
            }
            if (held & PAD_RIGHT) {
                backB++;
            }
            if (backB < 0) {
                backB = 0;
            }
            if (backB > 0xFF) {
                backB = 0xFF;
            }
            break;
        }
        case 7:
            sEffectCursorLine = 9;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (FogIsOn()) {
                    FogOff();
                    fog = 0;
                } else {
                    FogOn();
                    fog = 1;
                }
            }
            break;
        case 8: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 10;
            if (held & PAD_LEFT) {
                fogNear -= fabsf(fogNear * 0.02f);
            }
            if (held & PAD_RIGHT) {
                fogNear += fabsf(fogNear * 0.02f);
            }
            break;
        }
        case 9: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 11;
            if (held & PAD_LEFT) {
                fogNearStep -= 0.01;
            }
            if (held & PAD_RIGHT) {
                fogNearStep += 0.01;
            }
            if (fogNearStep < 0.0f) {
                fogNearStep = 0.0f;
            }
            break;
        }
        case 10: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 12;
            if (held & PAD_LEFT) {
                fogFar -= fabsf(fogFar * 0.02f);
            }
            if (held & PAD_RIGHT) {
                fogFar += fabsf(fogFar * 0.02f);
            }
            break;
        }
        case 11: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 13;
            if (held & PAD_LEFT) {
                fogFarStep -= 0.01;
            }
            if (held & PAD_RIGHT) {
                fogFarStep += 0.01;
            }
            if (fogFarStep < 0.0f) {
                fogFarStep = 0.0f;
            }
            break;
        }
        case 12: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 14;
            if (held & PAD_LEFT) {
                fogR--;
            }
            if (held & PAD_RIGHT) {
                fogR++;
            }
            if (fogR < 0) {
                fogR = 0;
            }
            if (fogR > 0xFF) {
                fogR = 0xFF;
            }
            break;
        }
        case 13: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 15;
            if (held & PAD_LEFT) {
                fogG--;
            }
            if (held & PAD_RIGHT) {
                fogG++;
            }
            if (fogG < 0) {
                fogG = 0;
            }
            if (fogG > 0xFF) {
                fogG = 0xFF;
            }
            break;
        }
        case 14: {
            u32 held = gFieldPad->held;

            sEffectCursorLine = 16;
            if (held & PAD_LEFT) {
                fogB--;
            }
            if (held & PAD_RIGHT) {
                fogB++;
            }
            if (fogB < 0) {
                fogB = 0;
            }
            if (fogB > 0xFF) {
                fogB = 0xFF;
            }
            break;
        }
        case 15:
            sEffectCursorLine = 17;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                wipe->step = 0;
                wipe->unk4 = 0;
                wipe->on = ~wipe->on & 1;
            }
            break;
        case 16:
            sEffectCursorLine = 18;
            if (gFieldPad->pressed & PAD_LEFT) {
                wipe->type--;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                wipe->type++;
            }
            if (wipe->type < 0) {
                wipe->type = 0;
            }
            break;
        case 17:
            sEffectCursorLine = 19;
            if (gFieldPad->pressed & PAD_LEFT) {
                wipe->subType--;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                wipe->subType++;
            }
            if (wipe->subType < 0) {
                wipe->subType = 0;
            }
            break;
        case 18:
            sEffectCursorLine = 20;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                wipe->step = 0;
                wipe->unk4 = 0;
                wipe->in = ~wipe->in & 1;
            }
            break;
        }
    }
    back = gBackColor = (backR << 16) | (backG << 8) | backB;
    njSetBackColor(back, back, back);
    fadeColor = (fadeR << 16) | (fadeG << 8) | fadeB;
    fogColor = (fogR << 16) | (fogG << 8) | fogB;
    FadeSet(fadeColor, fadeRate);
    FogSetRange(fogNear, fogNearStep, fogFar, fogFarStep);
    FogSetColor(fogColor);
    DebugPuts((sEffectCursorLine + 5) | 0x10000, gDebugLineCursorMark);
    DebugPuts(0x20005, STR_0023CAA0);
    DebugPrintf(0x20006, STR_0023CAB0, fadeR / 255.0f);
    DebugPrintf(0x20007, STR_0023CAC8, fadeG / 255.0f);
    DebugPrintf(0x20008, STR_0023CAE0, fadeB / 255.0f);
    DebugPrintf(0x20009, STR_0023CAF8, fadeRate);
    DebugPuts(0x2000A, STR_0023CB10);
    DebugPrintf(0x2000B, STR_0023CB20, backR);
    DebugPrintf(0x2000C, STR_0023CB30, backG);
    DebugPrintf(0x2000D, STR_0023CB40, backB);
    DebugPrintf(0x2000E, STR_0023CB50, gDebugOffOn[fog]);
    DebugPrintf(0x2000F, STR_0023CB60, fogNear);
    DebugPrintf(0x20010, STR_0023CB78, fogNearStep);
    DebugPrintf(0x20011, STR_0023CB90, fogFar);
    DebugPrintf(0x20012, STR_0023CB78, fogFarStep);
    DebugPrintf(0x20013, STR_0023CAB0, fogR / 255.0f);
    DebugPrintf(0x20014, STR_0023CAC8, fogG / 255.0f);
    DebugPrintf(0x20015, STR_0023CAE0, fogB / 255.0f);
    DebugPrintf(0x20016, STR_0023CBA8, gDebugOffOn[wipe->on]);
    DebugPrintf(0x20017, STR_0023CBB8, wipe->type);
    DebugPrintf(0x20018, STR_0023CBC8, wipe->subType);
    DebugPrintf(0x20019, STR_0023CBD8, gDebugOutIn[wipe->in]);
}

/* the PARTY page: party size, collision, encounters, joining and leaving */
void DebugPartyPage(void) {
    char *names[3] = {gDebugCollisionNoneText, STR_0023CC60, STR_0023CC68};
    char *sides[2] = {gDebugPartyRemoveText, gDebugPartyAddText};
    FieldActor *member;

    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugPartyCursor--;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugPartyCursor++;
        }
        if (gDebugPartyCursor >= 8) {
            gDebugPartyCursor = 0;
        }
        if (gDebugPartyCursor < 0) {
            gDebugPartyCursor = 7;
        }
        switch (gDebugPartyCursor) {
        case 0:
            gDebugPartyCursorLine = 0;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gDebugDispFlags & 1) {
                    gDebugDispFlags &= 0xFE;
                } else {
                    gDebugDispFlags |= 1;
                }
            }
            break;
        case 1: {
            u32 pressed = gFieldPad->pressed;
            s32 count;

            gDebugPartyCursorLine = 1;
            count = gParty.count;
            if (pressed & PAD_LEFT) {
                count--;
            }
            if (pressed & PAD_RIGHT) {
                count++;
            }
            if (count <= 0) {
                count = 1;
            }
            if (count > 10) {
                count = 10;
            }
            gParty.count = count;
            break;
        }
        case 2: {
            s32 level = gFieldCollisionMode;
            s32 changed;

            gDebugPartyCursorLine = 2;
            changed = 0;
            if (gFieldPad->pressed & PAD_LEFT) {
                level--;
                changed = 1;
                if (level < 0) {
                    gFieldCollisionMode = 0;
                    level = 0;
                } else {
                    gFieldCollisionMode = level;
                }
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                level++;
                changed++;
                if (level >= 3) {
                    gFieldCollisionMode = 2;
                    level = 2;
                } else {
                    gFieldCollisionMode = level;
                }
            }
            if (changed) {
                member = PartyMemberGet(0);
                if (level == 0) {
                    member->attr &= ~4;
                } else {
                    member->attr |= 4;
                }
            }
            break;
        }
        case 3:
            gDebugPartyCursorLine = 5;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                gDebugPartyMapColl = ~gDebugPartyMapColl & 1;
                MapCollSetFlags(gDebugPartyMapColl);
            }
            break;
        case 4:
            gDebugPartyCursorLine = 6;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                FieldMonsterContactSet(~FieldMonsterContactGet() & 1);
            }
            break;
        case 5:
            gDebugPartyCursorLine = 7;
            if (gFieldPad->pressed & PAD_LEFT) {
                if (--gDebugPartyMember < 0) {
                    gDebugPartyMember = 0;
                }
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                if (++gDebugPartyMember >= gParty.count) {
                    gDebugPartyMember = gParty.count - 1;
                }
            }
            break;
        case 6:
            gDebugPartyCursorLine = 0x13;
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugPartyMemberId--;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugPartyMemberId++;
            }
            if (gDebugPartyMemberId <= 0) {
                gDebugPartyMemberId = 1;
            }
            if (gDebugPartyMemberId >= 8) {
                gDebugPartyMemberId = 7;
            }
            break;
        case 7:
            gDebugPartyCursorLine = 0x14;
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                gDebugPartyAddMode = gDebugPartyAddMode == 0;
            }
            if (gFieldPad->pressed & PAD_B) {
                if (gDebugPartyAddMode) {
                    PartyAddMember(gDebugPartyMemberId);
                    EvtScnrFlagSet((u16)(gDebugPartyMemberId + 0x7FF), 1);
                } else {
                    FieldPartyRemove(gDebugPartyMemberId);
                    EvtScnrFlagSet((u16)(gDebugPartyMemberId + 0x7FF), 0);
                }
            }
            break;
        default:
            gDebugPartyCursor = 0;
            gDebugPartyCursorLine = 0;
            break;
        }
    }
    member = PartyMemberGet(gDebugPartyMember);
    while (member == NULL) {
        member = PartyMemberGet(--gDebugPartyMember);
    }
    DebugPrintf(0xA0002, STR_0023CC88);
    DebugPuts((gDebugPartyCursorLine + 5) | 0x10000, gDebugLineCursorMark);
    DebugPrintf(0x20005, STR_0023CC90, gDebugOffOn[gDebugDispFlags & 1]);
    DebugPrintf(0x20006, STR_0023CCA0, gParty.count);
    DebugPrintf(0x20007, STR_0023CCB0, names[gFieldCollisionMode]);
    DebugPrintf(0x20008, STR_0023CCC0, member->model->pos[0], member->model->pos[1], member->model->pos[2]);
    DebugPrintf(0x20009, STR_0023CCE0, member->onTarget);
    DebugPrintf(0x2000A, STR_0023CCF0, gDebugOffOn[gDebugPartyMapColl]);
    DebugPrintf(0x2000B, STR_0023CD08, gDebugOffOn[FieldMonsterContactGet()]);
    DebugPrintf(0x2000C, STR_0023CD18, gDebugPartyMember);
    DebugPrintf(0x2000D, STR_0023CD28, member->chrNo);
    DebugPrintf(0x2000E, STR_0023CD38, member->mode);
    DebugPrintf(0x2000F, STR_0023CD48, member->attr);
    DebugPrintf(0x20010, STR_0023CD58, member->speed);
    DebugPrintf(0x160010, STR_0023CD68, member->df);
    DebugPrintf(0x20011, STR_0023CD70, member->vector[0], member->vector[1], member->vector[2]);
    DebugPrintf(0x20012, STR_0023CD90, (f32)(member->direction * 360.0 / 65536.0));
    DebugPrintf(0x20013, STR_0023CDA0, member->status);
    {
        FieldActorModel *model = member->model;

        DebugPrintf(0x20014, STR_0023CDB0, model->motion);
        DebugPrintf(0x110014, STR_0023CDC0, model->frame);
        DebugPrintf(0x20015, STR_0023CDD0, model->attr);
    }
    DebugPrintf(0x110015, STR_0023CDE0, member->status2);
    DebugPuts(0x20017, STR_0023CDF0);
    DebugPrintf(0x20018, STR_0023CE00, gDebugPartyMemberId);
    DebugPrintf(0x20019, STR_0023CE10, sides[gDebugPartyAddMode]);
}

/* the last 24 error messages, and a button to clear them */
void DebugErrorPage(void) {
    s32 i;

    njPrintC(0x20002, STR_0023CE48);
    njPrintC(0x20003, STR_0023CE58);
    if ((gFieldPad->held & PAD_Y) && (gFieldPad->pressed & PAD_B)) {
        NoteLogClear();
    }
    NoteLogGet(0x1E, gDebugErrorLines);
    for (i = 0; i < 24; i++) {
        if (gDebugErrorLines[i] != 0) {
            njPrint((i + 6) | 0x20000, STR_0023CE68, gDebugErrorLines[i]);
        }
    }
}

void DebugNindowsPage(void) {
    DebugPuts(0xA0002, STR_0023CE70);
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugNindowsCursor -= 1;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugNindowsCursor += 1;
        }
        if (gDebugNindowsCursor >= 2) {
            gDebugNindowsCursor = 0;
        }
        if (gDebugNindowsCursor < 0) {
            gDebugNindowsCursor = 1;
        }
        if (gDebugNindowsCursor == 0 && (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT))) {
            if (gDebugNindowsSwitch == 1) {
                gDebugNindowsSwitch = 0;
            } else {
                gDebugNindowsSwitch = 1;
            }
        }
    }
    DebugPuts((gDebugNindowsCursor + 5) | 0x10000, STR_0023CE78);
    DebugPuts(0x20005, STR_0023CE80);
    if (gDebugNindowsSwitch == 1) {
        DebugPuts(0xA0005, STR_0023CE88);
    } else {
        DebugPuts(0xA0005, STR_0023CE90);
    }
}

/* prints the frame times in milliseconds, colored by how bad they are */
void DebugPerfPrint(void) {
    f32 frame;
    f32 cpu;
    f32 vu;
    f32 gs;
    f32 *last;
    s32 color;
    s32 x;
    s16 y;
    frame = (((f32) syTmrCountToMicro(gPerfFrameTicks)) / 333.33f) + 4.0f;
    cpu = ((f32) syTmrCountToMicro(gFieldUpdateTime)) / 333.33f;
    vu = ((f32) syTmrCountToMicro(gFieldDrawTime)) / 333.33f;
    sysPerfStatsGet(&gPerfStats);
    gs = ((f32) syTmrCountToMicro(gPerfStats.gsTicks)) / 333.33f;
    gs += ((f32) syTmrCountToMicro((&gPerfStats)->vuTicks)) / 333.33f;
    if (DebugGetMode() == 1) {
        x = 0x1B;
        y = 0x1C;
    } else {
        x = ((gPerfCorner % 3) * 13) + 1;
        y = ((gPerfCorner / 3) * 12) + 4;
    }
    njPrint((x << 16) | y, STR_0023CE98, frame);
    do { /* matching quirk */
        if (cpu > 40.0f) {
            color = 0;
        } else
            if (cpu <= 20.0f) {
            color = 3;
        } else
            if (cpu <= 30.0f) {
            color = 2;
        } else
            if (cpu <= 40.0f) {
            color = 1;
        }
    }
    while (0);
    njPrintColor(gPerfColors[color]);
    njPrint((x << 16) | (y + 1), STR_0023CEB0, cpu);
    do { /* matching quirk */
        if (vu > 70.0f) {
            color = 0;
        } else
            if (vu <= 40.0f) {
            color = 3;
        } else
            if (vu <= 55.0f) {
            color = 2;
        } else
            if (vu <= 70.0f) {
            color = 1;
        }
    }
    while (0);
    njPrintColor(gPerfColors[color]);
    njPrint((x << 16) | (y + 2), STR_0023CEC8, vu);
    do { /* matching quirk */
        if (gs > 90.0f) {
            color = 0;
        } else
            if (gs <= 40.0f) {
            color = 3;
        } else
            if (gs <= 60.0f) {
            color = 2;
        } else
            if (gs <= 90.0f) {
            color = 1;
        }
    }
    while (0);
    last = &gs;
    njPrintColor(gPerfColors[color]);
    njPrint((x << 16) | (y + 3), STR_0023CEE0, gs);
    njPrintColor(0xFFB0B0B0);
}
