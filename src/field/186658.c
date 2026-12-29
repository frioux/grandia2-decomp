#include "common.h"
#include "field_debug.h"
#include "slots.h"
#include "field_pad.h"
#include "field_save.h"

extern s8 gDebugWindowSwitch;

/* the window page: switches the window debug flag */
void DebugWindowPage(void) {
    DebugColor(0xFFC00000);
    DebugPrintf(0x20002, STR_0023DF40);
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_LEFT) {
            gDebugWindowSwitch = 0;
        }
        if (gFieldPad->pressed & PAD_RIGHT) {
            gDebugWindowSwitch = 1;
        }
    }
    if (gDebugWindowSwitch != 0) {
        DebugPuts(0x140002, STR_0023DF58);
    } else {
        DebugPuts(0x140002, STR_0023DF70);
    }
    DebugColor(0xFFC0C0C0);
}

typedef struct {
    s8 digits[10];
} DigitCounts;

/* 10 to the power of n: the step for the digit under the cursor. */
static inline s32 Pow10(s32 n) {
    s32 p = 1;
    for (; n != 0; n--) {
        p *= 10;
    }
    return p;
}

/* moves the status page's cursor and steps the counter digit under it */
void DebugSaveTotalsInput(void) {
    DigitCounts counts = {STR_0023DF88};
    SaveStatus *save;
    s32 step;
    s32 n;
    s32 column;
    save = gSaveData;
    if (!(gFieldPad->held & PAD_Y)) {
        if (gFieldPad->pressed & PAD_X) {
            gDebugCursor.line--;
        }
        if (gDebugCursor.line < 0) {
            gDebugCursor.line = 8;
        }
        if (gDebugCursor.line > 8) {
            gDebugCursor.line = 0;
        }
        if (gFieldPad->pressed & PAD_RIGHT) {
            gDebugCursor.column++;
        }
        if (gFieldPad->pressed & PAD_LEFT) {
            gDebugCursor.column--;
        }
        if (gDebugCursor.column < 0) {
            gDebugCursor.column = 0;
        }
        if (gDebugCursor.column >= counts.digits[gDebugCursor.line]) {
            gDebugCursor.column = counts.digits[gDebugCursor.line] - 1;
        }
        column = gDebugCursor.column + 1;
        n = counts.digits[gDebugCursor.line] - column;
        step = Pow10(n);

        if (gFieldPad->pressed & PAD_DOWN) {
            switch (gDebugCursor.line) {
                case 0:
                    save->gold -= step;
                    break;

                case 1:
                    save->skillPoints -= step;
                    break;

                case 2:
                    save->magicPoints -= step;
                    break;

                case 3:
                    save->ai -= step;
                    break;

                case 4:
                    save->encounters -= step;
                    break;

                case 5:
                    save->escapes -= step;
                    break;

                case 6:
                    save->defeats -= step;
                    break;

                case 7:
                    save->continues -= step;
                    break;

                case 8:
                    if (step == 1) {
                        save->playFrames -= 30;
                    } else if (step == 10) {
                        save->playFrames -= 300;
                    } else if (step == 100) {
                        save->playFrames -= 1800;
                    } else if (step == 1000) {
                        save->playFrames -= 18000;
                    } else if (step == 10000) {
                        save->playFrames -= 108000;
                    } else if (step == 100000) {
                        save->playFrames -= 1080000;
                    } else if (step == 1000000) {
                        save->playFrames -= 10800000;
                    }
                    break;

                case 9:
                    break;
            }
        }
        if (gFieldPad->pressed & PAD_UP) {
            switch (gDebugCursor.line) {
                case 0:
                    save->gold += step;
                    break;

                case 1:
                    save->skillPoints += step;
                    break;

                case 2:
                    save->magicPoints += step;
                    break;

                case 3:
                    save->ai += step;
                    break;

                case 4:
                    save->encounters += step;
                    break;

                case 5:
                    save->escapes += step;
                    break;

                case 6:
                    save->defeats += step;
                    break;

                case 7:
                    save->continues += step;
                    break;

                case 8:
                    if (step == 1) {
                        save->playFrames += 30;
                    } else if (step == 10) {
                        save->playFrames += 300;
                    } else if (step == 100) {
                        save->playFrames += 1800;
                    } else if (step == 1000) {
                        save->playFrames += 18000;
                    } else if (step == 10000) {
                        save->playFrames += 108000;
                    } else if (step == 100000) {
                        save->playFrames += 1080000;
                    } else if (step == 1000000) {
                        save->playFrames += 10800000;
                    }
                    break;

                case 9:
                    break;
            }
        }
        if (save->gold > 9999999) {
            save->gold = 9999999;
        }
        if (save->gold < 0) {
            save->gold = 0;
        }
        if (save->skillPoints > 99999) {
            save->skillPoints = 99999;
        }
        if (save->skillPoints < 0) {
            save->skillPoints = 0;
        }
        if (save->magicPoints > 99999) {
            save->magicPoints = 99999;
        }
        if (save->magicPoints < 0) {
            save->magicPoints = 0;
        }
        if (save->ai < 0) {
            save->ai = 0;
        }
        if (save->encounters > 9999999) {
            save->encounters = 9999999;
        }
        if (save->encounters < 0) {
            save->encounters = 0;
        }
        if (save->escapes > 9999999) {
            save->escapes = 9999999;
        }
        if (save->escapes < 0) {
            save->escapes = 0;
        }
        if (save->defeats > 9999999) {
            save->defeats = 9999999;
        }
        if (save->defeats < 0) {
            save->defeats = 0;
        }
        if (save->continues > 9999999) {
            save->continues = 9999999;
        }
        if (save->continues < 0) {
            save->continues = 0;
        }
        if (save->playFrames > 107999970) {
            save->playFrames = 107999970;
        }
        if (save->playFrames < 0) {
            save->playFrames = 0;
        }
    }
}
