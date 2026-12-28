#include "common.h"

void func_002A6A48(s32, ...);
s32 func_002A9D18(s32, s32, u16);
s32 func_002A9D50(s32, s32, u16);
typedef struct {
    u8 pad[0xC];
    u8 *out;
} Sink;
typedef struct {
    volatile s32 fd;
    volatile s32 remain;
    volatile u32 count;
    volatile s32 active;
    u8 *ptr;
    u8 *buf;
    Sink *sink;
} Stream;
void func_002A5BA8(Sink *);
extern char D_004010F0[];
extern char D_00401118[];
extern char D_00401130[];
extern char D_00401148[];
void func_002A5C28(s32 mode, s32 n, Stream *s) {
    s32 r2;
    u16 *hdr;

    switch (mode) {
    case 1:
    case 2:
        if (n != 0) {
            if (s->count + n > 320) {
                func_002A6A48(D_004010F0);
            }
            n = func_002A9D18(s->fd, s->count + s->buf, n);
            if (n < 0) {
                func_002A6A48(D_00401118);
            }
            s->count += n;
        } else {
            hdr = (u16 *)s->buf;
            for (n = 12; n < *hdr; n++) {
                *s->sink->out = s->buf[n];
                func_002A5BA8(s->sink);
            }
            s->count = 0;
        }
        break;
    case 3:
        r2 = func_002A9D50(s->fd, s->ptr, s->remain);
        if (r2 < 0) {
            func_002A6A48(D_00401130, r2);
            s->active = 0;
        } else {
            s->ptr += r2;
            s->remain -= r2;
        }
        break;
    case 4:
        if (s->remain != 0) {
            func_002A6A48(D_00401148, s->remain);
        }
        s->active = 0;
        break;
    }
}
