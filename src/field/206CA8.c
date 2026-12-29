#include "common.h"
#include "slots.h"

extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern void FieldMonsterContactSet(s32);
extern s8 *IniSkipAssign(s8 *text);
extern s8 *IniReadDecimal(s8 *text, s32 *value);
extern s8 *IniReadHex(s8 *text, s32 *value);
extern s8 *IniReadWord(s8 *text, s8 **start);
extern s8 *IniLineEnd(s8 *text);
extern void *FieldGdFsOpen(char *name, s32 dir);
extern s32 FieldGdFsRead(void *file, s32 sectors, void *buffer);
extern s32 gFieldIniStartMap;
extern s32 gFieldIniStartPoint;
extern s8 gFieldIniDevMode;
extern s32 gFieldIniMainFlag;
extern s32 gFieldIniExp;
extern s32 gFieldIniGold;
extern s32 D_002396E8;
extern s32 D_002396EC;
extern s8 gFieldIniAllItems;
extern s8 gFieldIniMonsterContact;
extern s8 gDebugEnabled;
extern s8 D_00239800;
extern s8 gPerfShow;
extern s32 gFieldProgramDir;
extern u8 gFieldIniPartyMembers[];

/* reads the field's settings file */
void FieldIniRead(void) {
    void *file;
    s8 *buffer = NULL;
    s8 *text;
    s8 *end;
    s8 *word;
    s32 size, sectors, value;
    s32 failed;
    s32 slot;

    do {
        file = FieldGdFsOpen(STR_00244B08, gFieldProgramDir);
        if (file == NULL) {
            return;
        }
        gdFsGetFileSize(file, &size);
        gdFsGetFileSctSize(file, &sectors);
        if (buffer == NULL) {
            buffer = FieldHeapAlloc(sectors * 2048);
        }
        failed = FieldGdFsRead(file, sectors, buffer);
        gdFsClose(file);
    } while (failed != 0);
    text = buffer;
    end = buffer + size;
    while (text < end) {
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
            if (strncmp(text, STR_00244B18, 14) == 0) {
                text += 15;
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
            if (strncmp(text, STR_00244B28, 6) == 0) {
                text += 6;
                if (isdigit(*text)) {
                    slot = *text++ - '0';
                }
                text = IniReadDecimal(IniSkipAssign(text), &value);
                gFieldIniPartyMembers[slot] = value;
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244B30, 9) == 0) {
                text += 9;
                gFieldIniStartMap = 0;
                text = IniReadHex(IniSkipAssign(text), &gFieldIniStartMap);
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244B40, 11) == 0) {
                text += 11;
                gFieldIniStartPoint = 0;
                text = IniReadHex(IniSkipAssign(text), &gFieldIniStartPoint);
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244B50, 15) == 0) {
                text = IniReadWord(IniSkipAssign(text + 15), &word);
                if (strncmp(word, STR_00244B60, 2) == 0) {
                    gFieldIniDevMode = 1;
                }
                if (strncmp(word, STR_00244B68, 3) == 0) {
                    gFieldIniDevMode = 0;
                }
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244B70, 10) == 0) {
                text = IniReadWord(IniSkipAssign(text + 10), &word);
                if (strncmp(word, STR_00244B60, 2) == 0) {
                    D_00239800 = 1;
                }
                if (strncmp(word, STR_00244B68, 3) == 0) {
                    D_00239800 = 0;
                }
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244B80, 5) == 0) {
                text = IniReadWord(IniSkipAssign(text + 5), &word);
                if (strncmp(word, STR_00244B60, 2) == 0) {
                    gDebugEnabled = 1;
                }
                if (strncmp(word, STR_00244B68, 3) == 0) {
                    gDebugEnabled = 0;
                }
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244B88, 9) == 0) {
                text = IniReadWord(IniSkipAssign(text + 9), &word);
                if (strncmp(word, STR_00244B60, 2) == 0) {
                    gPerfShow = 1;
                }
                if (strncmp(word, STR_00244B68, 3) == 0) {
                    gPerfShow = 0;
                }
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244B98, 7) == 0) {
                text = IniReadWord(IniSkipAssign(text + 7), &word);
                FieldMonsterContactSet(1);
                if (strncmp(word, STR_00244B60, 2) == 0) {
                    gFieldIniMonsterContact = 1;
                }
                if (strncmp(word, STR_00244B68, 3) == 0) {
                    gFieldIniMonsterContact = 0;
                }
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244BA0, 4) == 0) {
                text = IniReadWord(IniSkipAssign(text + 4), &word);
                if (strncmp(word, STR_00244B60, 2) == 0) {
                    gFieldIniAllItems = 1;
                }
                if (strncmp(word, STR_00244B68, 3) == 0) {
                    gFieldIniAllItems = 0;
                }
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244BA8, 9) == 0) {
                text = IniReadDecimal(IniSkipAssign(text + 9), &gFieldIniMainFlag);
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244BB8, 3) == 0) {
                text = IniReadDecimal(IniSkipAssign(text + 3), &gFieldIniExp);
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244BC0, 4) == 0) {
                text = IniReadDecimal(IniSkipAssign(text + 4), &gFieldIniGold);
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244BC8, 2) == 0) {
                text = IniReadDecimal(IniSkipAssign(text + 2), &D_002396E8);
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244BD0, 2) == 0) {
                text = IniReadDecimal(IniSkipAssign(text + 2), &D_002396EC);
                text = IniLineEnd(text);
            } else {
                while (*text++ != '\n') {
                }
            }
            break;
        }
    }
    FieldHeapFree(buffer);
}
