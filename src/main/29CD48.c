/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

char *strstr(const char *searchee, const char *lookfor) {
    if (*searchee == 0) {
        if (*lookfor)
            return (char *) NULL;
        return (char *) searchee;
    }

    while (*searchee) {
        u32 i;
        i = 0;

        while (1) {
            if (lookfor[i] == 0) {
                return (char *) searchee;
            }

            if (lookfor[i] != searchee[i]) {
                break;
            }
            i++;
        }
        searchee++;
    }

    return (char *) NULL;
}
