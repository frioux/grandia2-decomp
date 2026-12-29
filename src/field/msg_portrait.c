/*
 * The speakers' portraits.
 */
#include "common.h"
#include "field_msg.h"
#include "slots.h"

typedef struct {
    s32 word[7];
} Words28; /* copied to the stack and not used */

/* A request to render a line of text into video memory. */
typedef struct {
    u8 *font;
    s32 page;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    s32 stride;
    char *text;
    s32 pad20[4];
} TextRender;

extern u8 *gMsgFaceData;
extern u8 msgFaceTexList[];
extern Words28 gMsgPortraitUnused;
extern u8 gMsgTextColor;  /* text color */
extern u16 gTextFlags;
extern u8 gTextTexList[];

s32 MsgNameCopy(s32 face, char *name);
void TextRenderString(TextRender *render, s32 length);

void MsgPortraitShow(u16 index, u8 face, u8 side);

/* empties the three speaker portraits */
void MsgPortraitsInit(void) {
    s32 i;

    for (i = 0; i < MSG_PORTRAITS; i++) {
        gPortraits[i].face = 0xFF;
        gPortraits[i].state = 0xFF;
        gPortraits[i].loaded = 0xFF;
        gPortraits[i].named = 0xFF;
        gPortraits[i].nameLength = 0;
    }
}

/* Loads picture `index` of the chunked block at gMsgFaceData (chunk: tag, size,
 * data) after its first chunk. */
void MsgPortraitUpload(s32 slot, s32 index) {
    Words28 unused = gMsgPortraitUnused;
    u8 *chunk = gMsgFaceData;
    s32 i;

    chunk += 4;
    chunk += *(s32 *)chunk + 4;
    for (i = 0; i < index; i++) {
        chunk += 4;
        chunk += *(s32 *)chunk + 4;
    }
    chunk += 0x10;
    (*(s32 (**)(u8 *))njSetTextureSlot)(msgFaceTexList);
    (*(s32 (**)(s32, u8 *, s32, s32))njReLoadTextureNumSlot)(slot, chunk, 0x40800000, 0);
}

/* Script code 0x18: shows `face` on `side`, or with face 0xFF removes it. */
void MsgPortraitSet(u8 face, u8 side) {
    s32 i;

    for (i = side != 0; i < MSG_PORTRAITS; i++) {
        if (face == 0xFF) {
            if (gPortraits[i].side == side) {
                gPortraits[i].state = 2;
                gPortraits[i].face = face;
                gPortraits[i].loaded = face;
                gPortraits[i].named = face;
                gPortraits[i].nameLength = 0;
                return;
            }
        } else if (gPortraits[i].state == 0xFF || gPortraits[i].side == side) {
            MsgPortraitShow(i, face, side);
            return;
        }
    }
}

/* Puts `face` in portrait slot `index`; renders its name plate on the left. */
void MsgPortraitShow(u16 index, u8 face, u8 side) {
    char name[0x20];
    TextRender render;
    s32 length;
    s32 width = 0x100; /* one variable for both arms; matters for registers */

    if (gPortraits[index].face == face && gPortraits[index].side == side && gPortraits[index].state == 1) {
        return;
    }
    if (face != 0xFF && side == 0 && gPortraits[index].face != face) {
        sysMemset(name, 0, 0x20);
        length = MsgNameCopy(face, name);
        gPortraits[index].nameLength = length;
        if (gPortraits[index].named == 0xFF) {
            gPortraits[index].named = 0;
        } else {
            gPortraits[index].named++;
        }
        if (length != 0) {
            render.font = gTextTexList;
            if (gPortraits[index].named == 1) {
                render.page = 5;
            } else {
                render.page = 4;
            }
            render.height = 0x18;
            if (gPortraits[index].nameLength < 8) {
                render.width = width;
                render.x = (0x60 - gPortraits[index].nameLength * 12) >> 1;
            } else {
                render.x = 0;
                render.width = width;
            }
            gTextFlags |= 2;
            render.stride = 0x100;
            render.y = 0;
            render.text = name;
            gMsgTextColor = 0xF;
            TextRenderString(&render, length);
            gMsgTextColor = 0xF;
            gTextFlags &= ~2;
        }
    } else {
        gPortraits[index].nameLength = 0;
    }
    if (face < 0x30) {
        gPortraits[index].state = 1;
        gPortraits[index].side = side;
        gPortraits[index].face = face;
        if (gPortraits[index].loaded == 0xFF) {
            gPortraits[index].loaded = 0;
        } else {
            gPortraits[index].loaded++;
        }
        if (gPortraits[index].loaded == 1) {
            MsgPortraitUpload(index * 2 | 1, face);
        } else {
            MsgPortraitUpload(index * 2, face);
        }
    } else {
        gPortraits[index].face = 0xFF;
        gPortraits[index].state = 1;
        gPortraits[index].side = side;
    }
}
