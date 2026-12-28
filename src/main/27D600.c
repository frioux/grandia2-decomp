/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern char *_scePadStateStrTable[8];
extern char _scePadEmptyStr[];

void strcpy(char *, char *);
void scePadStateIntToStr(u32 arg0, char *arg1) {
    if (arg0 < 4) {
        strcpy(arg1, _scePadStateStrTable[arg0]);
        return;
    }
    *arg1 = _scePadEmptyStr[0];
}
