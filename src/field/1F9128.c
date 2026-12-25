#include "common.h"

extern char D_00244580[];
extern s32 D_0023A34C;
extern s32 func_00207D00(char *, s32);
extern s32 func_00207BD8(s32, s32, void *);
extern s32 func_00233D00(void *);

/* reads a file whole and hands it to func_00233D00 */
void func_001F9128(void) {
    s32 info[2];
    s32 file = func_00207D00(D_00244580, D_0023A34C);
    void *data;

    (*(s32 (**)(s32, s32 *)) 0x100354)(file, &info[0]);
    (*(s32 (**)(s32, s32 *)) 0x100350)(file, &info[1]);
    data = (*(void *(**)(s32)) 0x1017A8)(info[1] << 11);
    while (func_00207BD8(file, info[1], data) != 0) {
    }
    (*(void (**)(s32)) 0x100308)(file);
    func_00233D00(data);
    (*(void (**)(void *)) 0x101798)(data);
}
