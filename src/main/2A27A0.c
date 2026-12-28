#include "common.h"

struct _reent {
    u8 pad[0x30];
    s32 _current_category;
    const char *_current_locale;
};
extern char D_00400F98[];
extern char D_00400F88[];
s32 strcmp(const char *, const char *);
char *func_002A27A0(struct _reent *p, s32 category, const char *locale) {
    if (locale) {
        if (strcmp(locale, D_00400F98) && strcmp(locale, D_00400F88))
            return 0;
        p->_current_category = category;
        p->_current_locale = locale;
    }
    return D_00400F98;
}
