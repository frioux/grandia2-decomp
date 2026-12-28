/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    s64 quot;
    s64 rem;
} ldiv_t;

ldiv_t ldiv(s64 num, s64 denom) {
    ldiv_t r;

    r.quot = num / denom;
    r.rem = num % denom;
    if (num >= 0 && r.rem < 0) {
        ++r.quot;
        r.rem -= denom;
    } else if (num < 0 && r.rem > 0) {
        --r.quot;
        r.rem += denom;
    }
    return (r);
}
