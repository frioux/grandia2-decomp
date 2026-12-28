/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 400: the disc keeps more unused copies of the divisors, in a larger frame. */
#include "common.h"

typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} sceCdlLOCCD;

static inline u8 itob(int i) {
    return ((i / 10) << 4) + i % 10;
}

sceCdlLOCCD *sceCdIntToPos(int i, sceCdlLOCCD *p) {
    i += 150;
    p->sector = itob(i % 75);
    i /= 75;
    p->second = itob(i % 60);
    p->minute = itob(i / 60);
    return p;
}
