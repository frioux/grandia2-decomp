#include "common.h"

s32 sysIniReadLine(const char *src, char *dst, s32 *pos) {
    s32 result = 0;
    s32 i = 0;

    if (src[*pos] == 0) {
        result = -1;
        goto end;
    }
    do { /* the wrapper is needed to match */
    loop:
        if (src[*pos] == '\r') {
            if (src[++(*pos)] == '\n') {
                ++(*pos);
            }
            goto end;
        }
        dst[i] = src[*pos];
        ++(*pos);
        i++;
        if (src[*pos] != 0) {
            goto loop;
        }
        result = (i != 0) ? 0 : -1;
    } while (0); /* the loop form is what gets the disc's branch layout */
end:
    dst[i] = 0;
    return result;
}
