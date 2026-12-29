#include "common.h"
#include "slots.h"

extern s32 gTitleAfsState;
extern s32 gTitleAfsReadBuffer;
extern s32 gTitleAfsReadSectors;
extern s32 TitleSoftResetRequested(void);
extern s32 TitleSoftReset(void);
extern s32 TitleRetryWait(void);

s32 TitleAfsGetState(s32 arg0) {
    s32 one = 1; /* matching quirk */

    gTitleAfsState = (*(s32 (**)())afsGetStateSlot)(arg0);
    if (TitleSoftResetRequested() == one) {
        TitleSoftReset();
    }
    if (gTitleAfsState == 1 || gTitleAfsState == 4) {
        TitleRetryWait();
        (*(s32 (**)(s32, s32, s32))afsReadSlot)(arg0, gTitleAfsReadSectors, gTitleAfsReadBuffer);
        return 2;
    }
    return gTitleAfsState;
}
