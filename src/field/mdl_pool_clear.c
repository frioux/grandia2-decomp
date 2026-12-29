/*
 * Emptying the model pool. Alone in its file: it was built with the old
 * assembler, unlike its neighbours.
 */

#include "common.h"
#include "field_mdlpool.h"

#pragma oldas

extern s32 ChrModelCountParts(void *);

void MdlPoolClear(void) {
    MdlPool *pool = gMdlPool;
    u32 *word;
    u32 *end;

    pool->models->count = 0;
    pool->chrs->count = 0;
    pool->nodes->count = 0;
    pool->wordTop = pool->wordStart;
    pool->qwordTop = pool->qwordStart;
    for (word = (u32 *) pool->qwordStart, end = (u32 *) pool->qwordEnd; word < end;) {
        *word++ = 0;
        *word++ = 0;
        *word++ = 0;
        *word++ = 0;
    }
    pool->tex.top = pool->tex.start;
}
