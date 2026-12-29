#include "common.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x10];
} Clock;
extern Clock gFieldStartDate;
extern s32 gPlayTimeSessionSeconds;

void PlayTimeSessionSeconds(void) {
    Clock now;
    s32 end;
    s32 start;

    (*(void (**)(Clock *))syRtcGetDateSlot)(&now);
    syRtcDateToCount(&now, &end);
    syRtcDateToCount(&gFieldStartDate, &start);
    gPlayTimeSessionSeconds = end - start;
}
