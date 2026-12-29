/*
 * Emptying the model pool. Alone in its file: it was built with the old
 * assembler, unlike its neighbours.
 */

#include "common.h"
#include "field_mdlpool.h"

#pragma oldas

s32 MdlPoolClear(void) {
    MdlPool *pool = gMdlPool;
    u32 *word;
    u32 *end;

    pool->models->count = 0;
    pool->chrs->count = 0;
    pool->nodes->count = 0;
    pool->words.top = pool->words.start;
    pool->qwords.top = pool->qwords.start;
    for (word = pool->qwords.start, end = pool->qwords.end; word < end;) {
        *word++ = 0;
        *word++ = 0;
        *word++ = 0;
        *word++ = 0;
    }
    pool->tex.top = pool->tex.start;
}
