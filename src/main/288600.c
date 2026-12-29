/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

s32 _sceMpegHeapRemain(void *arg0) {
    return (*(s32 *)((u8 *)(arg0) + 0) + *(s32 *)((u8 *)(arg0) + 4)) - *(s32 *)((u8 *)(arg0) + 8);
}

/* the fields of libmpeg's decoder state used here */
typedef struct {
    s32 isEnd;
    u8 pad4[0x90];
    s32 decodeModeI;
    s32 decodeModeP;
    s32 decodeModeB;
    s32 countI;
    s32 countP;
    s32 countB;
    u8 padAC[0x28];
    s32 firstFieldStructure;
    u32 imageAddr;
} SceMpegSys;

typedef struct {
    u8 pad0[0x40];
    SceMpegSys *sys;
} sceMpeg;

extern s32 _sceMpegPictureDone;
extern s32 picture_structure;
void _sceMpegErrorf(char *, u32);
u32 _getHeader(void);
s32 _decodePicture(sceMpeg *, s32, s32);
s32 _sceMpegOutputLastFrame(sceMpeg *);

s32 _sceMpegDecodeNextPicture(sceMpeg *mp) {
    SceMpegSys *s;
    u32 code;
    s32 r;

    code = 1;
    r = 0;
    s = mp->sys;
    s->isEnd = 0;
    if (s->imageAddr & 0x3F) {
        _sceMpegErrorf(STR_003FFDB8, s->imageAddr);
        return -1;
    }
    _sceMpegPictureDone = 0;
    do {
        if (r != -1) {
            do {
                code = _getHeader();
            } while (code != 0 && picture_structure != s->firstFieldStructure);
        }
        switch (code) {
        case 0:
            _sceMpegOutputLastFrame(mp);
            s->isEnd = 1;
            break;
        case 1:
            s->countB = 0;
            s->countP = 0;
            s->countI = 0;
            r = _decodePicture(mp, 0, s->decodeModeI);
            s->countI++;
            break;
        case 2:
            r = _decodePicture(mp, s->countP, s->decodeModeP);
            s->countP++;
            break;
        case 3:
        case 4:
            r = _decodePicture(mp, s->countB, s->decodeModeB);
            s->countB++;
            break;
        }
    } while (_sceMpegPictureDone == 0);
    return 1;
}
