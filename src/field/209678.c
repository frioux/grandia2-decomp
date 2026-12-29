#include "common.h"
#pragma oldas

typedef struct {
    u8 pad0[0x18];
    s32 *nodes;
    s32 *large;
    s32 *small;
    u8 *bumpStart;
    u8 *bumpTop;
    u8 *bumpEnd;
    u32 *wordStart;
    u32 *wordTop;
    u32 *wordEnd;
    u8 *start;
    u8 *top;
    u8 *end;
} Context;
extern Context *gMdlPool;

void func_00209678(void) {
    Context *context = gMdlPool;
    u32 *word;
    u32 *end;
    *context->nodes = 0;
    *context->large = 0;
    *context->small = 0;
    context->bumpTop = context->bumpStart;
    context->wordTop = context->wordStart;
    for (word = context->wordStart, end = context->wordEnd; word < end;) {
        *word++ = 0;
        *word++ = 0;
        *word++ = 0;
        *word++ = 0;
    }
    context->top = context->start;
}
