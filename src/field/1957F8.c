#include "common.h"
#include "field_msg.h"
#include "field_pad.h"

extern s8 gMsgTextColor;

typedef struct {
    u8 kind;
    u8 frame;
    u16 x;
    u16 y;
    u16 time;
} MsgCursor;

extern MsgCursor D_00236DB0;

void func_001957F8(s8 value) {
    gMsgTextColor = value;
}

void MsgCursorSet(u8 kind, u16 x, u16 y) {
    D_00236DB0.kind = kind;
    D_00236DB0.x = x;
    D_00236DB0.y = y;
    D_00236DB0.frame = 0;
    D_00236DB0.time = 0;
}

#define NAME_SIZE 0x12

/* An item record; its name comes first, padded with spaces. */
typedef struct {
    u8 name[0x50];
} Item;

typedef struct {
    u8 b[3];
} ChoiceTail;

extern Item *mapModelTable;
extern ChoiceTail D_0023FCE0;
extern u8 *gMsgBuiltBuffer; /* buffer for messages built in memory */
extern u16 gMsgAutoCloseTimer; /* frames until the message closes itself */
extern u8 *gSaveData; /* the game's save data */

void MsgReset(void);
void MsgPlaySound(s32 sound);
void func_00191D90(void);
void func_001956E8(s32 arg);
void func_0019EC30(u8 *text, u32 *width, s32 length);

/* Builds and runs a choice of up to three items. */
void func_00195828(s16 item0, s16 item1, s16 item2) {
    s32 length[3];
    s32 count[3];
    u32 width[4];
    u8 text[3][0x12];
    s16 items[3];
    u8 newline = 0x1F;
    u16 head = 0x8017;
    u16 next = 0x17;
    u8 box = 2;
    ChoiceTail tail = D_0023FCE0;
    char label[11] = STR_0023FCE8;
    u16 size;
    s32 i;
    s32 j;
    s32 offset;
    items[0] = item0;
    items[1] = item1;
    items[2] = item2;
    text[2][0] = 0x22;
    text[1][0] = 0x22;
    length[2] = 1;
    length[1] = 1;
    length[0] = 1;
    count[2] = 1;
    count[1] = 1;
    size = 0;
    text[0][0] = 0x22;
    count[0] = 1;
    if ((D_00236CC0.id & 0xF000) == 0xE000) {
        func_001956E8(2);
        D_00236CC0.id = 0xFFFF;
        D_00236CE8.state = 0xFF;
        gMsgAutoCloseTimer = 0;
    }
    for (i = 0; i < 3; i++) {
        if (items[i] != 0) {
            j = 0;
            if (mapModelTable[items[i]].name[0] == 0x20) {
                while (((++j) < 0x12) && (mapModelTable[items[i]].name[j] == 0x20)) {
                }
            }
            for (; j < 0x12; j++) {
                text[i][length[i]++] = mapModelTable[items[i]].name[j];
                count[i]++;
            }
        }
    }
    if (items[0] != 0) {
        size += 0x2000;
    }
    if (items[1] != 0) {
        size += 0x2000;
    }
    if (items[2] != 0) {
        size += 0x2000;
    }
    width[3] = 0;
    width[2] = 0;
    width[1] = 0;
    width[0] = 0;
    func_0019EC30(text[0], &width[0], count[0]);
    func_0019EC30(text[1], &width[1], count[1]);
    func_0019EC30(text[2], &width[2], count[2]);
    width[3] = width[0];
    if (width[3] < width[1]) {
        width[3] = width[1];
    }
    if (width[3] < width[2]) {
        width[3] = width[2];
    }
    func_0019EC30((u8 *) label, &width[3], 11);
    offset = 5;
    size |= width[3];
    func_00191D90();
    ((void *(*)(void *, s32, s32)) (*((s32 *) 0x10199C)))(gMsgBuiltBuffer, 0, 0x400);
    ((void *(*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(gMsgBuiltBuffer, &head, 2);
    ((void *(*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(gMsgBuiltBuffer + 2, &size, 2);
    ((void *(*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(gMsgBuiltBuffer + 4, text[0], length[0]);
    ((void *(*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(gMsgBuiltBuffer + (length[0] + 4), (u8 *) label, 11);
    {
        u8 *end = gMsgBuiltBuffer + (length[0] + 15);
        length[0] += 11;
        ((void *(*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(end, &newline, 1);
    }
    if (items[1] != 0) {
        u8 *line = gMsgBuiltBuffer + 5;

        offset = 6;
        ((void *(*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(line + length[0], text[1], length[1]);
        ((void *(*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))((gMsgBuiltBuffer + length[1]) + (length[0] + 5), (u8 *) label, 11);
        length[1] += 11;
        ((void *(*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))((gMsgBuiltBuffer + length[1]) + (length[0] + 5), &newline, 1);
    }
    if (items[2] != 0) {
        ((void *(*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))((gMsgBuiltBuffer + length[1]) + (length[0] + offset), text[2], length[2]);
        ((void *(*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))((((gMsgBuiltBuffer + offset) + length[0]) + length[1]) + length[2], (u8 *) label, 11);
        length[2] += 11;
    }
    ((void *(*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))((((gMsgBuiltBuffer + offset) + length[0]) + length[1]) + length[2], tail.b, 3);
    offset += 3;
    ((void *(*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))((((gMsgBuiltBuffer + offset) + length[0]) + length[1]) + length[2], &next, 2);
    offset += 2;
    ((void *(*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))((((gMsgBuiltBuffer + offset) + length[0]) + length[1]) + length[2], &box, 1);
    MsgReset();
    D_00236CC0.id = 0xC000;
    D_00236CC0.script = gMsgBuiltBuffer;
    gSaveData[0x22] |= 0x80;
    gFieldPad->pressed &= 0xFFFFFFF9;
    MsgPlaySound(9);
}
