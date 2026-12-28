/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 400 */
#include "common.h"

typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} sceCdlLOC;





static __inline__ s32 itob(s32 v) {
    return v / 10 * 16 + v % 10;
}

sceCdlLOC *sceCdIntToPos(s32 i, sceCdlLOC *p) {
    i += 150;
    p->sector = itob(i % 75);
    i /= 75;
    p->second = itob(i % 60);
    i /= 60;
    p->minute = itob(i);
    return p;
}
