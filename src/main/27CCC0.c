/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern char D_003FEA60[];
extern void printf(char *);

void sceDmaLastSyncTime(void) {
    printf(D_003FEA60);
}
