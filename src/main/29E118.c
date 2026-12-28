/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

struct __sFILE;
struct _reent;
s32 __swsetup(struct __sFILE *);
s32 _mbtowc_r(void *, s32 *, u8 *, s32, int *);
char *cvt(void *, double, s32, s32, char *, s32 *, s32, s32 *);
s32 exponent(char *, s32, s32);
s32 isinf(double);
s32 isnan(double);
s64 localeconv(void);
typedef char *va_list;
typedef u64 u_long;
typedef s64 quad_t;
typedef u32 size_t;
typedef s32 wchar_t;
struct _reent;
struct __sbuf {
    unsigned char *_base;
    int _size;
};
typedef struct __sFILE {
    unsigned char *_p;
    int _r;
    int _w;
    short _flags;
    short _file;
    struct __sbuf _bf;
} FILE;
struct __siov {
    void *iov_base;
    size_t iov_len;
};
struct __suio {
    struct __siov *uio_iov;
    int uio_iovcnt;
    int uio_resid;
};
struct lconv {
    char *decimal_point;
};
extern struct _reent *_impure_ptr;
extern int __mb_cur_max;
int __sbprintf(FILE *, const char *, va_list);
int __sprint(FILE *, struct __suio *);
void *memchr(const void *, int, size_t);
size_t strlen(const char *);
int _vfprintf_r(struct _reent *data, FILE *fp, const char *fmt0, va_list ap) {
    register char *fmt;
    register int ch;
    register int n, m;
    register char *cp;
    register struct __siov *iovp;
    register int flags;
    int ret;
    int width;
    int prec;
    char sign;
    wchar_t wc;
    char *decimal_point = ((struct lconv *(*)(void))localeconv)()->decimal_point;
    char softsign;
    double _double;
    int expt;
    int expsize;
    int ndig;
    char expstr[7];
    u_long _uquad;
    enum { OCT, DEC, HEX } base;
    int dprec;
    int realsz;
    int size;
    char *xdigs;

    struct __suio uio;
    struct __siov iov[8];
    char buf[(308 + 39 + 1)];
    char ox[2];
    int state = 0;

    static const char blanks[16] = {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ',
                                        ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '};
    static const char zeroes[16] = {'0', '0', '0', '0', '0', '0', '0', '0',
                                        '0', '0', '0', '0', '0', '0', '0', '0'};

    if (((((fp)->_flags & 0x0008) == 0 || (fp)->_bf._base == ((void *)0)) && __swsetup(fp)))
        return ((-1));

    if ((fp->_flags & (0x0002 | 0x0008 | 0x0010)) == (0x0002 | 0x0008) && fp->_file >= 0)
        return (__sbprintf(fp, fmt0, ap));

    fmt = (char *) fmt0;
    uio.uio_iov = iovp = iov;
    uio.uio_resid = 0;
    uio.uio_iovcnt = 0;
    ret = 0;

    for (;;) {
        cp = fmt;
        while ((n = _mbtowc_r(_impure_ptr, &wc, fmt, __mb_cur_max, &state)) > 0) {
            fmt += n;
            if (wc == '%') {
                fmt--;
                break;
            }
        }
        if ((m = fmt - cp) != 0) {
            { iovp->iov_base = (cp); iovp->iov_len = ( m); uio.uio_resid += ( m); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
            ret += m;
        }
        if (n <= 0)
            goto done;
        fmt++;

        flags = 0;
        dprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';

    rflag:
        ch = *fmt++;
    reswitch:
        switch (ch) {
        case ' ':
            if (!sign)
                sign = ' ';
            goto rflag;
        case '#':
            flags |= 0x001;
            goto rflag;
        case '*':
            if ((width = ((ap) += 8, *( int *) ((ap) - 8))) >= 0)
                goto rflag;
            width = -width;
        case '-':
            flags |= 0x004;
            goto rflag;
        case '+':
            sign = '+';
            goto rflag;
        case '.':
            if ((ch = *fmt++) == '*') {
                n = ((ap) += 8, *( int *) ((ap) - 8));
                prec = n < 0 ? -1 : n;
                goto rflag;
            }
            n = 0;
            while (((unsigned) ((ch) - '0') <= 9)) {
                n = 10 * n + ((ch) - '0');
                ch = *fmt++;
            }
            prec = n < 0 ? -1 : n;
            goto reswitch;
        case '0':
            flags |= 0x080;
            goto rflag;
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            n = 0;
            do {
                n = 10 * n + ((ch) - '0');
                ch = *fmt++;
            } while (((unsigned) ((ch) - '0') <= 9));
            width = n;
            goto reswitch;
        case 'L':
            flags |= 0x008;
            goto rflag;
        case 'h':
            flags |= 0x040;
            goto rflag;
        case 'l':
            if (*fmt == 'l') {
                fmt++;
                flags |= 0x020;
            } else {
                flags |= 0x010;
            }
            goto rflag;
        case 'q':
            flags |= 0x020;
            goto rflag;
        case 'c':
            *(cp = buf) = ((ap) += 8, *( int *) ((ap) - 8));
            size = 1;
            sign = '\0';
            break;
        case 'D':
            flags |= 0x010;
        case 'd':
        case 'i':
            _uquad = (flags & 0x010 ? ((ap) += 8, *( quad_t *) ((ap) - 8)) : flags & 0x040 ? (quad_t)(short) ((ap) += 8, *( int *) ((ap) - 8)) : (quad_t) ((ap) += 8, *( int *) ((ap) - 8)));
            if ((quad_t) _uquad < 0) {
                _uquad = -_uquad;
                sign = '-';
            }
            base = DEC;
            goto number;
        case 'e':
        case 'E':
        case 'f':
        case 'g':
        case 'G':
            if (prec == -1) {
                prec = 6;
            } else if ((ch == 'g' || ch == 'G') && prec == 0) {
                prec = 1;
            }

            if (flags & 0x008) {
                _double = (double) ((ap) += 8, *( long double *) ((ap) - 8));
            } else {
                _double = ((ap) += 8, *( double *) ((ap) - 8));
            }

            if (isinf(_double)) {
                if (_double < 0)
                    sign = '-';
                cp = STR_00400790;
                size = 3;
                break;
            }
            if (isnan(_double)) {
                cp = STR_00400798;
                size = 3;
                break;
            }

            flags |= 0x100;
            cp = cvt(data, _double, prec, flags, &softsign, &expt, ch, &ndig);
            if (ch == 'g' || ch == 'G') {
                if (expt <= -4 || expt > prec)
                    ch = (ch == 'g') ? 'e' : 'E';
                else
                    ch = 'g';
            }
            if (ch <= 'e') {
                --expt;
                expsize = exponent(expstr, expt, ch);
                size = expsize + ndig;
                if (ndig > 1 || flags & 0x001)
                    ++size;
            } else if (ch == 'f') {
                if (expt > 0) {
                    size = expt;
                    if (prec || flags & 0x001)
                        size += prec + 1;
                } else
                    size = prec + 2;
            } else if (expt >= ndig) {
                size = expt;
                if (flags & 0x001)
                    ++size;
            } else
                size = ndig + (expt > 0 ? 1 : 2 - expt);

            if (softsign)
                sign = '-';
            break;
        case 'n':
            if (flags & 0x010)
                *((ap) += 8, *( quad_t * *) ((ap) - 8)) = ret;
            else if (flags & 0x040)
                *((ap) += 8, *( short * *) ((ap) - 8)) = ret;
            else
                *((ap) += 8, *( int * *) ((ap) - 8)) = ret;
            continue;
        case 'O':
            flags |= 0x010;
        case 'o':
            _uquad = (flags & 0x010 ? ((ap) += 8, *( u_long *) ((ap) - 8)) : flags & 0x040 ? (u_long)(unsigned short) ((ap) += 8, *( int *) ((ap) - 8)) : (u_long) ((ap) += 8, *( unsigned int *) ((ap) - 8)));
            base = OCT;
            goto nosign;
        case 'p':
            _uquad = (u_long)(long) ((ap) += 8, *( void * *) ((ap) - 8));
            base = HEX;
            xdigs = STR_004007A0;
            flags |= 0x002;
            ch = 'x';
            goto nosign;
        case 's':
            if ((cp = ((ap) += 8, *( char * *) ((ap) - 8))) == ((void *)0))
                cp = STR_004007B8;
            if (prec >= 0) {
                char *p = memchr(cp, 0, prec);

                if (p != ((void *)0)) {
                    size = p - cp;
                    if (size > prec)
                        size = prec;
                } else
                    size = prec;
            } else
                size = strlen(cp);
            sign = '\0';
            break;
        case 'U':
            flags |= 0x010;
        case 'u':
            _uquad = (flags & 0x010 ? ((ap) += 8, *( u_long *) ((ap) - 8)) : flags & 0x040 ? (u_long)(unsigned short) ((ap) += 8, *( int *) ((ap) - 8)) : (u_long) ((ap) += 8, *( unsigned int *) ((ap) - 8)));
            base = DEC;
            goto nosign;
        case 'X':
            xdigs = STR_004007C0;
            goto hex;
        case 'x':
            xdigs = STR_004007A0;
        hex:
            _uquad = (flags & 0x010 ? ((ap) += 8, *( u_long *) ((ap) - 8)) : flags & 0x040 ? (u_long)(unsigned short) ((ap) += 8, *( int *) ((ap) - 8)) : (u_long) ((ap) += 8, *( unsigned int *) ((ap) - 8)));
            base = HEX;
            if (flags & 0x001 && _uquad != 0)
                flags |= 0x002;

        nosign:
            sign = '\0';
        number:
            if ((dprec = prec) >= 0)
                flags &= ~0x080;

            cp = buf + (308 + 39 + 1);
            if (_uquad != 0 || prec != 0) {
                switch (base) {
                case OCT:
                    do {
                        *--cp = ((_uquad & 7) + '0');
                        _uquad >>= 3;
                    } while (_uquad);
                    if (flags & 0x001 && *cp != '0')
                        *--cp = '0';
                    break;

                case DEC:
                    while (_uquad >= 10) {
                        *--cp = ((_uquad % 10) + '0');
                        _uquad /= 10;
                    }
                    *--cp = ((_uquad) + '0');
                    break;

                case HEX:
                    do {
                        *--cp = xdigs[_uquad & 15];
                        _uquad >>= 4;
                    } while (_uquad);
                    break;

                default:
                    cp = STR_004007D8;
                    size = strlen(cp);
                    goto skipsize;
                }
            }
            size = buf + (308 + 39 + 1) - cp;
        skipsize:
            break;
        default:
            if (ch == '\0')
                goto done;
            cp = buf;
            *cp = ch;
            size = 1;
            sign = '\0';
            break;
        }

        realsz = dprec > size ? dprec : size;
        if (sign)
            realsz++;
        else if (flags & 0x002)
            realsz += 2;

        if ((flags & (0x004 | 0x080)) == 0)
            { if ((n = (width - realsz)) > 0) { while (n > 16) { { iovp->iov_base = ( blanks); iovp->iov_len = ( 16); uio.uio_resid += ( 16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = ( blanks); iovp->iov_len = ( n); uio.uio_resid += ( n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };

        if (sign) {
            { iovp->iov_base = (&sign); iovp->iov_len = ( 1); uio.uio_resid += ( 1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
        } else if (flags & 0x002) {
            ox[0] = '0';
            ox[1] = ch;
            { iovp->iov_base = (ox); iovp->iov_len = ( 2); uio.uio_resid += ( 2); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
        }

        if ((flags & (0x004 | 0x080)) == 0x080)
            { if ((n = (width - realsz)) > 0) { while (n > 16) { { iovp->iov_base = ( zeroes); iovp->iov_len = ( 16); uio.uio_resid += ( 16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = ( zeroes); iovp->iov_len = ( n); uio.uio_resid += ( n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };

        { if ((n = (dprec - size)) > 0) { while (n > 16) { { iovp->iov_base = ( zeroes); iovp->iov_len = ( 16); uio.uio_resid += ( 16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = ( zeroes); iovp->iov_len = ( n); uio.uio_resid += ( n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };

        if ((flags & 0x100) == 0) {
            { iovp->iov_base = (cp); iovp->iov_len = ( size); uio.uio_resid += ( size); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
        } else {
            if (ch >= 'f') {
                if (_double == 0) {
                    { iovp->iov_base = (STR_004007F8); iovp->iov_len = ( 1); uio.uio_resid += ( 1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    if (expt < ndig || (flags & 0x001) != 0) {
                        { iovp->iov_base = (decimal_point); iovp->iov_len = ( 1); uio.uio_resid += ( 1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                        { if ((n = (ndig - 1)) > 0) { while (n > 16) { { iovp->iov_base = ( zeroes); iovp->iov_len = ( 16); uio.uio_resid += ( 16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = ( zeroes); iovp->iov_len = ( n); uio.uio_resid += ( n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };
                    }
                } else if (expt <= 0) {
                    { iovp->iov_base = (STR_004007F8); iovp->iov_len = ( 1); uio.uio_resid += ( 1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    { iovp->iov_base = (decimal_point); iovp->iov_len = ( 1); uio.uio_resid += ( 1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    { if ((n = (-expt)) > 0) { while (n > 16) { { iovp->iov_base = ( zeroes); iovp->iov_len = ( 16); uio.uio_resid += ( 16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = ( zeroes); iovp->iov_len = ( n); uio.uio_resid += ( n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };
                    { iovp->iov_base = (cp); iovp->iov_len = ( ndig); uio.uio_resid += ( ndig); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                } else if (expt >= ndig) {
                    { iovp->iov_base = (cp); iovp->iov_len = ( ndig); uio.uio_resid += ( ndig); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    { if ((n = (expt - ndig)) > 0) { while (n > 16) { { iovp->iov_base = ( zeroes); iovp->iov_len = ( 16); uio.uio_resid += ( 16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = ( zeroes); iovp->iov_len = ( n); uio.uio_resid += ( n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };
                    if (flags & 0x001)
                        { iovp->iov_base = (STR_00400800); iovp->iov_len = ( 1); uio.uio_resid += ( 1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                } else {
                    { iovp->iov_base = (cp); iovp->iov_len = ( expt); uio.uio_resid += ( expt); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    cp += expt;
                    { iovp->iov_base = (STR_00400800); iovp->iov_len = ( 1); uio.uio_resid += ( 1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    { iovp->iov_base = (cp); iovp->iov_len = ( ndig - expt); uio.uio_resid += ( ndig - expt); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                }
            } else {
                if (ndig > 1 || flags & 0x001) {
                    ox[0] = *cp++;
                    ox[1] = '.';
                    { iovp->iov_base = (ox); iovp->iov_len = ( 2); uio.uio_resid += ( 2); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    if (_double || flags & 0x001 == 0) {
                        { iovp->iov_base = (cp); iovp->iov_len = ( ndig - 1); uio.uio_resid += ( ndig - 1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                    } else
                        { if ((n = (ndig - 1)) > 0) { while (n > 16) { { iovp->iov_base = ( zeroes); iovp->iov_len = ( 16); uio.uio_resid += ( 16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = ( zeroes); iovp->iov_len = ( n); uio.uio_resid += ( n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };
                } else
                    { iovp->iov_base = (cp); iovp->iov_len = ( 1); uio.uio_resid += ( 1); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
                { iovp->iov_base = (expstr); iovp->iov_len = ( expsize); uio.uio_resid += ( expsize); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } };
            }
        }
        if (flags & 0x004)
            { if ((n = (width - realsz)) > 0) { while (n > 16) { { iovp->iov_base = ( blanks); iovp->iov_len = ( 16); uio.uio_resid += ( 16); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; n -= 16; } { iovp->iov_base = ( blanks); iovp->iov_len = ( n); uio.uio_resid += ( n); iovp++; if (++uio.uio_iovcnt >= 8) { if (__sprint(fp, &uio)) goto error; iovp = iov; } }; } };

        ret += width > realsz ? width : realsz;

        { if (uio.uio_resid && __sprint(fp, &uio)) goto error; uio.uio_iovcnt = 0; iovp = iov; };
    }
done:
    { if (uio.uio_resid && __sprint(fp, &uio)) goto error; uio.uio_iovcnt = 0; iovp = iov; };
error:
    return ((((fp)->_flags & 0x0040) != 0) ? (-1) : ret);
}
