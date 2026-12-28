#include "common.h"

#define STRNCMP (*(s32 (**)(s8 *, char *, s32))0x1019B0)
/* sets `var` from a value of "ON" or "OFF" */
#define FLAG(var, skip)                               \
    text = func_001854A8(func_001852F8(text + skip), &word); \
    if (STRNCMP(word, STR_0018EE50, 2) == 0) {    \
        var = 1;                                      \
    }                                                 \
    if (STRNCMP(word, STR_0018EE58, 3) == 0) {    \
        var = 0;                                      \
    }                                                 \
    text = func_00185510(text)

extern s32 D_00187C28;
extern s32 D_00187CB0;
extern s8 D_0018CA58;
extern s8 D_0018CA59;
extern s8 D_0018CA5A;
extern s32 func_001850A8();
extern s32 func_00185168();
extern s8 *func_00185278();
extern void func_001852A0();
extern s8 *func_001852F8(s8 *);
extern s8 *func_001854A8(s8 *, s8 **);
extern s8 *func_00185510(s8 *);

void func_00185548(void) {
    s32 size;
    s32 sectors;
    s8 *word;
    s8 *buf = NULL;
    s8 *text;
    s8 *end;
    s32 file;
    s32 result;

    do {
        file = func_00185168(STR_0018EE20, D_00187CB0);
        if (file == 0) {
            return;
        }
        (*(s32 (**)(s32, s32 *))0x100354)(file, &size);
        (*(s32 (**)(s32, s32 *))0x100350)(file, &sectors);
        if (buf == NULL) {
            buf = func_00185278(sectors << 11);
        }
        result = func_001850A8(file, sectors, buf);
        (*(s32 (**)(s32))0x100308)(file);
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
            if (STRNCMP(text, STR_0018EE30, 0xE) == 0) {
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
            if (STRNCMP(text, STR_0018EE40, 0xF) == 0) {
                FLAG(D_0018CA58, 0xF);
            } else if (STRNCMP(text, STR_0018EE60, 0xA) == 0) {
                FLAG(D_0018CA59, 0xA);
            } else if (STRNCMP(text, STR_0018EE70, 5) == 0) {
                FLAG(D_00187C28, 5);
            } else if (STRNCMP(text, STR_0018EE78, 9) == 0) {
                FLAG(D_0018CA5A, 9);
            } else {
                while (*text++ != '\n') {
                }
            }
            break;
        }
    }
    func_001852A0(buf);
}
