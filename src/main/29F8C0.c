#include "common.h"

struct __sFILE;
char *func_002A03C8(char *, char *);
s32 func_002A3C40(struct __sFILE *);
double func_00299FE8(const char *);
s64 func_0029DF48(s32, s32, s32);
s64 func_002A4190(s32, s32, s32);
s32 func_002A42B8(s32, struct __sFILE *);
typedef struct {
    u8 *_p;
    s32 _r;
} FILE;
typedef u32 size_t;
typedef u64 u_long;
extern const char D_00400DF1[];
extern const s16 D_00400980[];
size_t func_002A1D80(void *, size_t, size_t, FILE *);
f32 dptofp(double) __attribute__((const));
s32 func_0029F8C0(FILE *fp, const char *fmt0, char *ap) {
    char *fmt = (char *) fmt0;
    s32 c;
    size_t width;
    char *p;
    s32 n;
    s32 flags;
    char *p0;
    s32 nassigned;
    s32 nread;
    s32 base = 0;
    s32 nbytes = 1;
    s32 wc;
    char *lptr;

    u_long (*ccfn)() = 0;
    char ccltab[256];
    char buf[350];

    s16 *sp;
    s32 *ip;
    f32 *flp;
    double *dp;
    s64 *lp;

    nassigned = 0;
    nread = 0;
    for (;;) {
        wc = *fmt;
        fmt += nbytes;
        if (wc == 0)
            return nassigned;
        if (nbytes == 1 && ((D_00400DF1)[(unsigned) (wc)] & 8)) {
            for (;;) {
                if ((fp->_r <= 0 && func_002A3C40(fp)))
                    return nassigned;
                if (!((D_00400DF1)[(unsigned) (*fp->_p)] & 8))
                    break;
                nread++, fp->_r--, fp->_p++;
            }
            continue;
        }
        if (wc != '%')
            goto literal;
        width = 0;
        flags = 0;

    again:
        c = *fmt++;

        switch (c) {
        case '%':
        literal:
            lptr = fmt - nbytes;
            for (n = 0; n < nbytes; ++n) {
                if ((fp->_r <= 0 && func_002A3C40(fp)))
                    goto input_failure;
                if (*fp->_p != *lptr)
                    goto match_failure;
                fp->_r--, fp->_p++;
                nread++;
                ++lptr;
            }
            continue;

        case '*':
            flags |= 0x08;
            goto again;
        case 'l':
            flags |= 0x01;
            goto again;
        case 'L':
            flags |= 0x02;
            goto again;
        case 'h':
            flags |= 0x04;
            goto again;

        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            width = width * 10 + c - '0';
            goto again;

        case 'D':
            flags |= 0x01;
        case 'd':
            c = 3;
            ccfn = (u_long (*)()) func_0029DF48;
            base = 10;
            break;

        case 'i':
            c = 3;
            ccfn = (u_long (*)()) func_0029DF48;
            base = 0;
            break;

        case 'O':
            flags |= 0x01;
        case 'o':
            c = 3;
            ccfn = func_002A4190;
            base = 8;
            break;

        case 'u':
            c = 3;
            ccfn = func_002A4190;
            base = 10;
            break;

        case 'X':
        case 'x':
            flags |= 0x100;
            c = 3;
            ccfn = func_002A4190;
            base = 16;
            break;

        case 'E':
        case 'G':
        case 'e':
        case 'f':
        case 'g':
            c = 4;
            break;

        case 's':
            c = 2;
            break;

        case '[':
            fmt = func_002A03C8(ccltab, fmt);
            flags |= 0x20;
            c = 1;
            break;

        case 'c':
            flags |= 0x20;
            c = 0;
            break;

        case 'p':
            flags |= 0x10 | 0x100;
            c = 3;
            ccfn = func_002A4190;
            base = 16;
            break;

        case 'n':
            if (flags & 0x08)
                continue;
            if (flags & 0x04) {
                sp = ((ap) += 8, *( s16 * *) ((ap) - 8));
                *sp = nread;
            } else if (flags & 0x01) {
                lp = ((ap) += 8, *( s64 * *) ((ap) - 8));
                *lp = nread;
            } else {
                ip = ((ap) += 8, *( s32 * *) ((ap) - 8));
                *ip = nread;
            }
            continue;

        case '\0':
            return (-1);

        default:
            if (((D_00400DF1)[(unsigned) (c)] & 1))
                flags |= 0x01;
            c = 3;
            ccfn = (u_long (*)()) func_0029DF48;
            base = 10;
            break;
        }

        if ((fp->_r <= 0 && func_002A3C40(fp)))
            goto input_failure;

        if ((flags & 0x20) == 0) {
            while (((D_00400DF1)[(unsigned) (*fp->_p)] & 8)) {
                nread++;
                if (--fp->_r > 0)
                    fp->_p++;
                else if (func_002A3C40(fp))
                    goto input_failure;
            }
        }

        switch (c) {
        case 0:
            if (width == 0)
                width = 1;
            if (flags & 0x08) {
                size_t sum = 0;

                for (;;) {
                    if ((n = fp->_r) < width) {
                        sum += n;
                        width -= n;
                        fp->_p += n;
                        if (func_002A3C40(fp)) {
                            if (sum == 0)
                                goto input_failure;
                            break;
                        }
                    } else {
                        sum += width;
                        fp->_r -= width;
                        fp->_p += width;
                        break;
                    }
                }
                nread += sum;
            } else {
                size_t r = func_002A1D80((void *) ((ap) += 8, *( char * *) ((ap) - 8)), 1, width, fp);
                if (r == 0)
                    goto input_failure;
                nread += r;
                nassigned++;
            }
            break;

        case 1:
            if (width == 0)
                width = ~0;
            if (flags & 0x08) {
                n = 0;
                while (ccltab[*fp->_p]) {
                    n++, fp->_r--, fp->_p++;
                    if (--width == 0)
                        break;
                    if ((fp->_r <= 0 && func_002A3C40(fp))) {
                        if (n == 0)
                            goto input_failure;
                        break;
                    }
                }
                if (n == 0)
                    goto match_failure;
            } else {
                p0 = p = ((ap) += 8, *( char * *) ((ap) - 8));
                while (ccltab[*fp->_p]) {
                    fp->_r--;
                    *p++ = *fp->_p++;
                    if (--width == 0)
                        break;
                    if ((fp->_r <= 0 && func_002A3C40(fp))) {
                        if (p == p0)
                            goto input_failure;
                        break;
                    }
                }
                n = p - p0;
                if (n == 0)
                    goto match_failure;
                *p = 0;
                nassigned++;
            }
            nread += n;
            break;

        case 2:
            if (width == 0)
                width = ~0;
            if (flags & 0x08) {
                n = 0;
                while (!((D_00400DF1)[(unsigned) (*fp->_p)] & 8)) {
                    n++, fp->_r--, fp->_p++;
                    if (--width == 0)
                        break;
                    if ((fp->_r <= 0 && func_002A3C40(fp)))
                        break;
                }
                nread += n;
            } else {
                p0 = p = ((ap) += 8, *( char * *) ((ap) - 8));
                while (!((D_00400DF1)[(unsigned) (*fp->_p)] & 8)) {
                    fp->_r--;
                    *p++ = *fp->_p++;
                    if (--width == 0)
                        break;
                    if ((fp->_r <= 0 && func_002A3C40(fp)))
                        break;
                }
                *p = 0;
                nread += p - p0;
                nassigned++;
            }
            continue;

        case 3:
            if (--width > sizeof(buf) - 2)
                width = sizeof(buf) - 2;
            width++;
            flags |= 0x40 | 0x80 | 0x200;
            for (p = buf; width; width--) {
                c = *fp->_p;
                switch (c) {
                case '0':
                    if (base == 0) {
                        base = 8;
                        flags |= 0x100;
                    }
                    if (flags & 0x200)
                        flags &= ~(0x40 | 0x200 | 0x80);
                    else
                        flags &= ~(0x40 | 0x100 | 0x80);
                    goto ok;

                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                    base = D_00400980[base];
                    flags &= ~(0x40 | 0x100 | 0x80);
                    goto ok;

                case '8':
                case '9':
                    base = D_00400980[base];
                    if (base <= 8)
                        break;
                    flags &= ~(0x40 | 0x100 | 0x80);
                    goto ok;

                case 'A':
                case 'B':
                case 'C':
                case 'D':
                case 'E':
                case 'F':
                case 'a':
                case 'b':
                case 'c':
                case 'd':
                case 'e':
                case 'f':
                    if (base <= 10)
                        break;
                    flags &= ~(0x40 | 0x100 | 0x80);
                    goto ok;

                case '+':
                case '-':
                    if (flags & 0x40) {
                        flags &= ~0x40;
                        goto ok;
                    }
                    break;

                case 'x':
                case 'X':
                    if (flags & 0x100 && p == buf + 1) {
                        base = 16;
                        flags &= ~0x100;
                        goto ok;
                    }
                    break;
                }
                break;
            ok:
                *p++ = c;
                if (--fp->_r > 0)
                    fp->_p++;
                else if (func_002A3C40(fp))
                    break;
            }
            if (flags & 0x80) {
                if (p > buf)
                    (void) func_002A42B8(*--p, fp);
                goto match_failure;
            }
            c = p[-1];
            if (c == 'x' || c == 'X') {
                --p;
                func_002A42B8(c, fp);
            }
            if ((flags & 0x08) == 0) {
                u_long res;

                *p = 0;
                res = (*ccfn)(buf, (char **) ((void *)0), base);
                if (flags & 0x10)
                    *(((ap) += 8, *( void ** *) ((ap) - 8))) = (void *) (u32) res;
                else if (flags & 0x04) {
                    sp = ((ap) += 8, *( s16 * *) ((ap) - 8));
                    *sp = res;
                } else if (flags & 0x01) {
                    lp = ((ap) += 8, *( s64 * *) ((ap) - 8));
                    *lp = res;
                } else {
                    ip = ((ap) += 8, *( s32 * *) ((ap) - 8));
                    *ip = res;
                }
                nassigned++;
            }
            nread += p - buf;
            break;

        case 4:
            if (--width > sizeof(buf) - 2)
                width = sizeof(buf) - 2;
            width++;
            flags |= 0x40 | 0x80 | 0x100 | 0x200;
            for (p = buf; width; width--) {
                c = *fp->_p;
                switch (c) {
                case '0':
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                    flags &= ~(0x40 | 0x80);
                    goto fok;

                case '+':
                case '-':
                    if (flags & 0x40) {
                        flags &= ~0x40;
                        goto fok;
                    }
                    break;
                case '.':
                    if (flags & 0x100) {
                        flags &= ~(0x40 | 0x100);
                        goto fok;
                    }
                    break;
                case 'e':
                case 'E':
                    if ((flags & (0x80 | 0x200)) == 0x200) {
                        flags = (flags & ~(0x200 | 0x100)) | 0x40 | 0x80;
                        goto fok;
                    }
                    break;
                }
                break;
            fok:
                *p++ = c;
                if (--fp->_r > 0)
                    fp->_p++;
                else if (func_002A3C40(fp))
                    break;
            }
            if (flags & 0x80) {
                if (flags & 0x200) {
                    while (p > buf)
                        func_002A42B8(*--p, fp);
                    goto match_failure;
                }
                c = *--p;
                if (c != 'e' && c != 'E') {
                    (void) func_002A42B8(c, fp);
                    c = *--p;
                }
                (void) func_002A42B8(c, fp);
            }
            if ((flags & 0x08) == 0) {
                double res;

                *p = 0;
                res = func_00299FE8(buf);
                if (flags & 0x01) {
                    dp = ((ap) += 8, *( double * *) ((ap) - 8));
                    *dp = res;
                } else if (flags & 0x02) {
                    dp = ((ap) += 8, *( double * *) ((ap) - 8));
                    *dp = res;
                } else {
                    flp = ((ap) += 8, *( f32 * *) ((ap) - 8));
                    *flp = dptofp(res);
                }
                nassigned++;
            }
            nread += p - buf;
            break;
        }
    }
input_failure:
    return nassigned ? nassigned : -1;
match_failure:
    return nassigned;
}
