#include "common.h"
#include "slots.h"

/* sets `var` from a value of "ON" or "OFF" */
#define FLAG(var, skip)                               \
    text = IniReadWord(IniSkipAssign(text + skip), &word); \
    if (strncmp(word, STR_0018EE50, 2) == 0) {    \
        var = 1;                                      \
    }                                                 \
    if (strncmp(word, STR_0018EE58, 3) == 0) {    \
        var = 0;                                      \
    }                                                 \
    text = IniLineEnd(text)

extern s32 gTitleDebugMenu;
extern s32 gTitleIniDirectory;
extern s8 gTitleDebugMode;
extern s8 D_0018CA59;
extern s8 gTitleDebugPrintFlags;
extern s32 TitleGdFsRead();
extern s32 TitleGdFsOpen();
extern s8 *TitleHeapAlloc();
extern void TitleHeapFree();
extern s8 *IniSkipAssign(s8 *);
extern s8 *IniReadWord(s8 *, s8 **);
extern s8 *IniLineEnd(s8 *);

void TitleLoadIni(void) {
    s32 size;
    s32 sectors;
    s8 *word;
    s8 *buf = NULL;
    s8 *text;
    s8 *end;
    s32 file;
    s32 result;

    do {
        file = TitleGdFsOpen(STR_0018EE20, gTitleIniDirectory);
        if (file == 0) {
            return;
        }
        (*(s32 (**)(s32, s32 *))gdFsGetFileSizeSlot)(file, &size);
        gdFsGetFileSctSize(file, &sectors);
        if (buf == NULL) {
            buf = TitleHeapAlloc(sectors << 11);
        }
        result = TitleGdFsRead(file, sectors, buf);
        (*(s32 (**)(s32))gdFsCloseSlot)(file);
    } while (result != 0);
    end = buf + size;
    for (text = buf; text < end;) {
        switch (*text) {
        case ' ':
        case '\t':
            text++;
            break;
        case '\r':
            if (text[1] == '\n') {
                text += 2;
            }
            break;
        case '[':
            if (strncmp(text, STR_0018EE30, 0xE) == 0) {
                text += 0xF;
            } else {
                while (*text++ != '\n') {
                }
            }
            break;
        case '#':
            while (*text++ != '\n') {
            }
            break;
        default:
            if (strncmp(text, STR_0018EE40, 0xF) == 0) {
                FLAG(gTitleDebugMode, 0xF);
            } else if (strncmp(text, STR_0018EE60, 0xA) == 0) {
                FLAG(D_0018CA59, 0xA);
            } else if (strncmp(text, STR_0018EE70, 5) == 0) {
                FLAG(gTitleDebugMenu, 5);
            } else if (strncmp(text, STR_0018EE78, 9) == 0) {
                FLAG(gTitleDebugPrintFlags, 9);
            } else {
                while (*text++ != '\n') {
                }
            }
            break;
        }
    }
    TitleHeapFree(buf);
}
