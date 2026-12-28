/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern char *_scePadReqStateStrTable[3];

void strcpy(u8 *, char *);
extern u8 _scePadEmptyStr;
void scePadReqIntToStr(u32 arg0, u8 *arg1) {
    if (arg0 < 8) {
        strcpy(arg1, _scePadReqStateStrTable[arg0]);
        return;
    }
    *arg1 = _scePadEmptyStr;
}
