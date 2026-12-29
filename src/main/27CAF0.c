/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern char _sceDmaSendMStr[];
extern void printf(char *);

void sceDmaSendM(void) {
    printf(_sceDmaSendMStr);
}
