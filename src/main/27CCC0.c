/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern char _sceDmaLastSyncTimeStr[];
extern void printf(char *);

void sceDmaLastSyncTime(void) {
    printf(_sceDmaLastSyncTimeStr);
}
