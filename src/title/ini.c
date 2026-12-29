/* Reads the program's settings from the [START_OPTION] section of the field's
 * settings file. */
#include "common.h"
#include "slots.h"

extern s32 gTitleDebugMenu;
extern s32 gTitleIniDirectory;
extern s8 gTitleDebugMode;
extern s8 gTitleDebugDisplay; /* the file's debug display switch */
extern s8 gTitleDebugPrintFlags;
extern s32 TitleGdFsRead();
extern s32 TitleGdFsOpen();
extern s8 *TitleHeapAlloc();
extern void TitleHeapFree();

/* skips blanks, an '=' and the blanks after it */
s8 *IniSkipAssign(s8 *text) {
    while (*text == ' ' || *text == '\t') {
        text++;
    }
    if (*text == '=') {
        text++;
    }
    while (*text == ' ' || *text == '\t') {
        text++;
    }
    return text;
}

/* reads a decimal number */
s8 *IniReadDecimal(s8 *text, s32 *value) {
    s32 number = 0;
    s32 zero = '0';

    while (isdigit(*text) != 0) {
        number = number * 10;
        number = (number - zero) + (*(text++));
    }
    *value = number;
    return text;
}


/* reads a hexadecimal number */
s8 *IniReadHex(s8 *s, s32 *value) {
    s32 n = 0;

    while (isxdigit(*s)) {
        if (isdigit(*s)) {
            s32 t;

            n <<= 4;
            t = n - 0x30;
            n = t + *s++;
        } else {
            n <<= 4;
            n += -0x37 + toupper(*s++);
        }
    }
    *value = n;
    return s;
}

/* skips to the first byte of a word, and returns where it ends */
s8 *IniReadWord(s8 *text, s8 **start) {
    while (isalpha(*text) == 0) {
        text++;
    }
    *start = text;
    while (isxdigit(*text) != 0) {
        text++;
    }
    return text;
}

/* the newline that ends the line */
s8 *IniLineEnd(s8 *text) {
    if (*text != '\n') {
        do {
            text += 1;
        } while (*text != '\n');
    }
    return text;
}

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
                FLAG(gTitleDebugDisplay, 0xA);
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
