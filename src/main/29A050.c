/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

void *bsearch(const void *key, const void *base, u32 nmemb, u32 size, s32 (*compar)(const void *, const void *)) {
    void *current;
    u32 lower = 0;
    u32 upper = nmemb;
    u32 index;
    s32 result;

    if (nmemb == 0 || size == 0)
        return NULL;

    while (lower < upper) {
        index = (lower + upper) / 2;
        current = (void *) (((char *) base) + (index * size));

        result = compar(key, current);

        if (result < 0)
            upper = index;
        else if (result > 0)
            lower = index + 1;
        else
            return current;
    }

    return NULL;
}
