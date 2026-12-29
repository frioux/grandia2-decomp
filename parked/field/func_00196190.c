/* PARKED: score 1282 (880 bytes, the disc's size). The disc keeps the line
 * count and the memcpy addresses on the stack and reloads the upper half of
 * gMsgWideFont and the 0x17 in the loop; here gcc hoists both, so the saved
 * registers differ. A version with `c` unset on the first pass scores lower
 * (1260) but is wrong. Written with `goto` for the loop it matches the loop
 * body but not the code around it. */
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
    s8 unk5;
    u16 unk6;
} SndSlot;
typedef struct  {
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
s32 SndAlloc(s32 sound);
s32 SndPlay(s32 handle, s32 sound);
s32 SndSetVolume(s32 handle, s32 volume, s32 time);
void SndFree(s32 handle);
extern u8 gMsgWideFont;
extern u8 *gMsgBuiltBuffer;
extern u16 gMsgAutoCloseTimer;
extern u8 *gSaveData;

void MsgReset(void);
void MsgBufferAlloc(s32 size);
s32 FontIsHalfWidth(u16 code);
void FontGlyphMargins(u16 *code, s32 *left, s32 *right);

void MsgBuildFromString(u8 *text, s32 length) {
    u16 code;
    u16 head = 0x8017;
    s16 size;
    u16 next = 0x17;
    u8 box = 2;
    s16 width;
    s16 width2;
    s32 lines;
    s32 right;
    u32 step;
    s32 i;
    u8 *p;
    u8 c;
    s16 top;
    width = 0;
    p = text;
    width2 = 0;
    lines = 1;
    i = 0;
    do {
    }
    while (0);
    do {
    }
    while (0);
    if (length > 0) {
        do {
            if (c < 0x20) {
                if (!(width & 0xF)) {
                    width += 4;
                }
                c = *p;
                break;
            } else {
                s32 left;
                code = p[0];
                if (p[1] >= 0xF0) {
                    p++;
                    code += (*p) << 8;
                }
                gMsgWideFont = FontIsHalfWidth(code);
                p++;
                FontGlyphMargins(&code, &left, &right);
                if (gMsgWideFont == 0) {
                    s32 left;
                    step = (left + right) + 3;
                    if (step >= 0x1A) {
                        step = 0x18;
                    }
                } else {
                    s32 left;
                    step = (left + right) + 3;
                    if (step >= 0xE) {
                        step = 0xE;
                    }
                }
                if (lines == 1) {
                    width += step;
                    c = *p;
                    if (c == 0x1F) {
                        if (!(width & 0xF)) {
                            width += 4;
                        }
                        lines = 2;
                        p++;
                        c = *p;
                    }
                    if (c == 0x17) {
                        if (!(width & 0xF)) {
                            width += 4;
                        }
                        break;
                    }
                } else {
                    c = *p;
                    width2 += step;
                    if (c == 0x17) {
                        break;
                    }
                }
            }
            i++;
        }
        while (i < length);
    }
    top = lines << 13;
    do {
    }
    while (0);
    size = top | ((((width < width2) ? (width2) : (width)) - 1) & 0x1FFF);
    MsgBufferAlloc(size);
    (*((void *(**)(void *, s32, s32)) memsetSlot))(gMsgBuiltBuffer, 0, 0x400);
    (*((void *(**)(void *, void *, s32)) memcpySlot))(gMsgBuiltBuffer, &head, 2);
    (*((void *(**)(void *, void *, s32)) memcpySlot))(gMsgBuiltBuffer + 2, &size, 2);
    (*((void *(**)(void *, void *, s32)) memcpySlot))(gMsgBuiltBuffer + 4, text, length);
    (*((void *(**)(void *, void *, s32)) memcpySlot))(gMsgBuiltBuffer + (length + 4), &next, 2);
    (*((void *(**)(void *, void *, s32)) memcpySlot))(gMsgBuiltBuffer + (length + 6), &box, 1);
    if ((gMsgState.id == 0xFFFF) || ((gMsgState.id & 0xF000) == 0xE000)) {
        MsgReset();
        gMsgState.script = gMsgBuiltBuffer;
        gMsgState.id = 0xEF00;
        gSaveData[0x22] |= 0x80;
        gMsgAutoCloseTimer = 0x3C;
    }
}
