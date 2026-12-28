/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
/* volatile in delay slots */
#include "common.h"

extern void (*_sceMpegExtensionTable[11])(void);

void _extensionAndUserData(void);
void _flushBuffer(u32);
u32 _getBits(s32);
void _nextStartCode(void);
u32 _showBits(s32);
void _extensionAndUserData(void) {
    u32 code, id;

    _nextStartCode();
    while ((code = _showBits(32)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            _flushBuffer(32);
            id = _getBits(4);
            id = id > 10 ? 0 : id;
            _sceMpegExtensionTable[id]();
            _nextStartCode();
        } else {
            _flushBuffer(32);
            _nextStartCode();
        }
    }
}

/* from here to the next function: the fields of the decoder state used */
typedef struct {
    u8 pad0[0xD4];
    s32 firstFieldStructure;
} SceMpegSys;

typedef struct {
    u8 pad0[0x40];
    SceMpegSys *sys;
} sceMpeg;

extern sceMpeg *_sceMpegCurMp;
extern s32 D_003F8D58[2][2];
extern s32 D_003F8D68;
extern s32 picture_structure;
extern s32 top_field_first;
extern s32 frame_pred_frame_dct;
extern s32 D_003F8D78;
extern s32 D_003F8D7C;
extern s32 repeat_first_field;
extern s32 D_003F8D84;
extern s32 progressive_frame;
extern s32 D_003F8D8C;
extern s32 D_003F8D90;
extern s32 D_003F8D94;
extern s32 D_003F8D98;
extern s32 D_003F8D9C;
extern s32 D_003F8DA0;
extern s32 D_003F9474;
extern s32 D_003F9478;

void _pictureCodingExtension(void) {
    SceMpegSys *p;

    p = _sceMpegCurMp->sys;
    D_003F8D58[0][0] = _getBits(4);
    D_003F8D58[0][1] = _getBits(4);
    D_003F8D58[1][0] = _getBits(4);
    D_003F8D58[1][1] = _getBits(4);
    D_003F8D68 = _getBits(2);
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFFFCFFFF) | (D_003F8D68 << 16);
    picture_structure = _getBits(2);
    if (p->firstFieldStructure == 0) {
        p->firstFieldStructure = picture_structure;
    }
    top_field_first = _getBits(1);
    frame_pred_frame_dct = _getBits(1);
    D_003F8D78 = _getBits(1);
    D_003F9474 = _getBits(1);
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFFBFFFFF) | (D_003F9474 << 22);
    D_003F8D7C = _getBits(1);
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFFDFFFFF) | (D_003F8D7C << 21);
    D_003F9478 = _getBits(1);
    *(volatile u32 *)0x10002010 = (*(volatile u32 *)0x10002010 & 0xFFEFFFFF) | (D_003F9478 << 20);
    repeat_first_field = _getBits(1);
    D_003F8D84 = _getBits(1);
    progressive_frame = _getBits(1);
    D_003F8D8C = _getBits(1);
    if (D_003F8D8C != 0) {
        D_003F8D90 = _getBits(1);
        D_003F8D94 = _getBits(3);
        D_003F8D98 = _getBits(1);
        D_003F8D9C = _getBits(7);
        D_003F8DA0 = _getBits(8);
    }
}
