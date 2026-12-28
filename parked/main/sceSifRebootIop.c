/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 990 */
#include "common.h"
s32 printf(const char *, ...);
void func_002A7400(void);
void sceSifInitRpc(s32);
s32 sceSifRebootIop(char *);
s32 func_002A99B0(char *, s32);
extern char _sceSifRebootUdnlStr[];
extern char _sceSifRebootTooLongFmt[];
s32 sceSifRebootIop(char *arg0) {
    char buf[0x50];
    char *s;
    char *src;
    u8 *d;
    src = _sceSifRebootUdnlStr;
    for (s = arg0; *s != 0; s++) {
    }
    if ((u32)(s + 11 - arg0) > 0x50) {
        printf(_sceSifRebootTooLongFmt, arg0);
        return 0;
    }
    sceSifInitRpc(0);
    func_002A7400();
    d = buf;
    while (*src != 0) {
        *d++ = *src++;
    }
    while (*arg0 != 0) {
        *d++ = *arg0++;
    }
    *d = 0;
    return func_002A99B0(buf, 0);
}
