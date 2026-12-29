/*
 * FIELD.INI: the settings file the field reads at start, and what it sets
 * (start map, party, flags, money, items).
 */

#include "common.h"
#include "slots.h"

typedef struct  {
    u8 pad0[0x524];
    u8 members;
} Save;

extern s32 gFieldIniStartMap;
extern s32 gFieldIniStartPoint;
extern s8 gFieldIniPartyMembers[];
extern s32 gFieldIniMainFlag;
extern s32 gFieldIniExp;
extern s32 gFieldIniGold;
extern s32 gFieldIniSkillPoints;
extern s32 gFieldIniMagicPoints;
extern s8 gFieldIniAllItems;
extern s8 gFieldIniDevMode;
extern s8 gFieldIniMonsterContact;
extern s8 gDebugEnabled;
extern s8 gDebugInfoShow;
extern s8 gPerfShow;
extern Save *gSaveData;
extern s32 gFieldProgramArg;
extern void FieldMonsterContactSet(s32);
extern void EvtSystemFlagSet(s32, s32, s32);
extern void ProfileSetOn(volatile unsigned short);
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern void *FieldGdFsOpen(char *name, s32 dir);
extern s32 FieldGdFsRead(void *file, s32 sectors, void *buffer);
extern s32 gFieldProgramDir;

void FieldIniRead(void);

s32 FieldIniStartMapGet(void) {
    return gFieldIniStartMap;
}

s32 FieldIniStartPointGet(void) {
    return gFieldIniStartPoint;
}

s8 FieldIniPartyMemberGet(s32 arg0) {
    return gFieldIniPartyMembers[arg0];
}

s32 FieldIniMainFlagGet(void) {
    return gFieldIniMainFlag;
}

s32 FieldIniExpGet(void) {
    return gFieldIniExp;
}

s32 FieldIniGoldGet(void) {
    return gFieldIniGold;
}

s32 FieldIniSkillPointsGet(void) {
    return gFieldIniSkillPoints;
}

s32 FieldIniMagicPointsGet(void) {
    return gFieldIniMagicPoints;
}

s8 FieldIniAllItemsGet(void) {
    return gFieldIniAllItems;
}

void FieldIniApply(void) {
    s32 i;
    gFieldIniPartyMembers[0] = 1;
    gFieldIniPartyMembers[1] = 2;
    gFieldIniPartyMembers[2] = 4;
    gFieldIniPartyMembers[3] = 6;
    for (i = 4; i < 10; i++) {
        gFieldIniPartyMembers[i] = 4;
    }
    FieldIniRead();
    if (gFieldIniDevMode == 0) {
        gDebugInfoShow = 0;
        gPerfShow = 0;
        gFieldIniMonsterContact = 1;
        gDebugEnabled = 0;
        ProfileSetOn(0);
    }
    if (gFieldProgramArg & 0x10) {
        gDebugEnabled = 0;
    }
    EvtSystemFlagSet(0x19, 6, gFieldIniDevMode);
    EvtSystemFlagSet(0x19, 7, gDebugEnabled);
    if (!(gFieldProgramArg & 1)) {
        if (gFieldProgramArg & 0x10) {
            gSaveData->members = 0;
        } else {
            FieldMonsterContactSet(gFieldIniMonsterContact);
            for (i = 0; i < 4; i++) {
                s32 bit = 1 << (8 - gFieldIniPartyMembers[i]);
                gSaveData->members |= bit;
            }
        }
    }
}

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
char *IniReadHex(char *p, s32 *out) {
    s32 value = 0;

    while (isxdigit(*p) != 0) {
        if (isdigit(*p) != 0) {
            value <<= 4;
            value += *p++ - '0';
        } else {
            value <<= 4;
            value += toupper(*p++) - 0x37;
        }
    }
    *out = value;
    return p;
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

s8 *IniLineEnd(s8 *arg0) {
    s8 *var_a0;

    var_a0 = arg0;
    if (*var_a0 != 0xA) {
        do {
            var_a0 += 1;
        } while (*var_a0 != 0xA);
    }
    return var_a0;
}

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
                    gDebugInfoShow = 1;
                }
                if (strncmp(word, STR_00244B68, 3) == 0) {
                    gDebugInfoShow = 0;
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
                text = IniReadDecimal(IniSkipAssign(text + 2), &gFieldIniSkillPoints);
                text = IniLineEnd(text);
            } else if (strncmp(text, STR_00244BD0, 2) == 0) {
                text = IniReadDecimal(IniSkipAssign(text + 2), &gFieldIniMagicPoints);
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
