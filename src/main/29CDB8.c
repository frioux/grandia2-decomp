/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"
#pragma oldas

struct _reent;
void Bfree(void *, void *);
double _strtod_r(struct _reent *, const char *, char **);
double ulp(double);
typedef struct _Bigint {
    struct _Bigint *_next;
    s32 _k, _maxwds, _sign, _wds;
    u32 _x[1];
} _Bigint;
struct _reent {
    s32 _errno;
};
union double_union {
    double d;
    u32 i[2];
};
extern const double __mprec_tens[];
extern const double __mprec_bigtens[];
extern const double __mprec_tinytens[];
extern const double __infinity;
double dpdiv(double, double);
_Bigint *Balloc(struct _reent *, s32);
_Bigint *s2b(struct _reent *, const char *, s32, s32, u32);
_Bigint *i2b(struct _reent *, s32);
_Bigint *mult(struct _reent *, _Bigint *, _Bigint *);
_Bigint *pow5mult(struct _reent *, _Bigint *, s32);
_Bigint *lshift(struct _reent *, _Bigint *, s32);
s32 __mcmp(_Bigint *, _Bigint *);
_Bigint *__mdiff(struct _reent *, _Bigint *, _Bigint *);
_Bigint *d2b(struct _reent *, double, s32 *, s32 *);
s64 __fixdfdi(double);
double ratio(_Bigint *, _Bigint *);
void *memcpy(void *, const void *, u32);
double _strtod_r(struct _reent *ptr, const char *s00, char **se) {
    s32 bb2, bb5, bbe, bd2, bd5, bbbits, bs2, c, dsign, e1, esign, i, j, k, nd, nd0, nf, nz, nz0, sign;
    s64 e;
    const char *s, *s0, *s1;
    double aadj, aadj1, adj;
    s64 L;
    u32 y;
    u64 z;
    union double_union rv, rv0;
    _Bigint *bb, *bb1, *bd, *bd0, *bs, *delta;
    sign = nz0 = nz = 0;
    rv.d = 0.;
    for (s = s00;; s++)
        switch (*s) {
        case '-':
            sign = 1;
        case '+':
            if (*++s == '\0')
                goto ret0;
        default:
            goto break2;
        case 0:
        ret0:
            s = s00;
            goto ret;
        case '\t':
        case '\n':
        case '\v':
        case '\f':
        case '\r':
        case ' ':
            continue;
        }
break2:
    if (*s == '0') {
        nz0 = 1;
        while (*++s == '0')
            ;
        if (!*s)
            goto ret;
    }
    s0 = s;
    y = z = 0;
    for (nd = nf = 0; (c = *s) >= '0' && c <= '9'; nd++, s++)
        if (nd < 9)
            y = 10 * y + c - '0';
        else if (nd < 16)
            z = 10 * z + c - '0';
    nd0 = nd;
    if (c == '.') {
        c = *++s;
        if (!nd) {
            for (; c == '0'; c = *++s)
                nz++;
            if (c > '0' && c <= '9') {
                s0 = s;
                nf += nz;
                nz = 0;
                goto have_dig;
            }
            goto dig_done;
        }
        for (; c >= '0' && c <= '9'; c = *++s) {
        have_dig:
            nz++;
            if (c -= '0') {
                nf += nz;
                for (i = 1; i < nz; i++)
                    if (nd++ < 9)
                        y *= 10;
                    else if (nd <= 15 + 1)
                        z *= 10;
                if (nd++ < 9)
                    y = 10 * y + c;
                else if (nd <= 15 + 1)
                    z = 10 * z + c;
                nz = 0;
            }
        }
    }
dig_done:
    e = 0;
    if (c == 'e' || c == 'E') {
        if (!nd && !nz && !nz0) {
            s = s00;
            goto ret;
        }
        s00 = s;
        esign = 0;
        switch (c = *++s) {
        case '-':
            esign = 1;
        case '+':
            c = *++s;
        }
        if (c >= '0' && c <= '9') {
            while (c == '0')
                c = *++s;
            if (c > '0' && c <= '9') {
                e = c - '0';
                s1 = s;
                while ((c = *++s) >= '0' && c <= '9')
                    e = 10 * e + c - '0';
                if (s - s1 > 8)
                    e = 9999999;
                if (esign)
                    e = -e;
            } else
                e = 0;
        } else
            s = s00;
    }
    if (!nd) {
        if (!nz && !nz0)
            s = s00;
        goto ret;
    }
    e1 = e -= nf;
    if (!nd0)
        nd0 = nd;
    k = nd < 15 + 1 ? nd : 15 + 1;
    rv.d = y;
    if (k > 9)
        rv.d = __mprec_tens[k - 9] * rv.d + z;
    bd0 = 0;
    if (nd <= 15) {
        if (!e)
            goto ret;
        if (e > 0) {
            if (e <= 22) {
                rv.d *= __mprec_tens[e];
                goto ret;
            }
            i = 15 - nd;
            if (e <= 22 + i) {
                e -= i;
                rv.d *= __mprec_tens[i];
                rv.d *= __mprec_tens[e];
                goto ret;
            }
        } else if (e >= -22) {
            rv.d = dpdiv(rv.d,  __mprec_tens[-e]);
            goto ret;
        }
    }
    e1 += nd - k;
    if (e1 > 0) {
        if ((i = e1 & 15))
            rv.d *= __mprec_tens[i];
        if (e1 &= ~15) {
            if (e1 > 308) {
            ovfl:
                ptr->_errno = 34;
                rv.d = __infinity;
                if (bd0)
                    goto retfree;
                goto ret;
            }
            if ((e1 >>= 4)) {
                for (j = 0; e1 > 1; j++, e1 >>= 1)
                    if (e1 & 1)
                        rv.d *= __mprec_bigtens[j];
                (rv .i[1]) -= 53 * 0x100000;
                rv.d *= __mprec_bigtens[j];
                if ((z = (rv .i[1]) & 0x7ff00000) > 0x100000 * (1024 + 1023 - 53))
                    goto ovfl;
                if (z > 0x100000 * (1024 + 1023 - 1 - 53)) {
                    (rv .i[1]) = (0xfffff | 0x100000 * (1024 + 1023 - 1));
                    (rv .i[0]) = 0xffffffff;
                } else
                    (rv .i[1]) += 53 * 0x100000;
            }
        }
    } else if (e1 < 0) {
        e1 = -e1;
        if ((i = e1 & 15))
            rv.d = dpdiv(rv.d,  __mprec_tens[i]);
        if (e1 &= ~15) {
            e1 >>= 4;
            if (e1 >= 1 << 5)
                goto undfl;
            for (j = 0; e1 > 1; j++, e1 >>= 1)
                if (e1 & 1)
                    rv.d *= __mprec_tinytens[j];
            rv0.d = rv.d;
            rv.d *= __mprec_tinytens[j];
            if (!rv.d) {
                rv.d = 2. * rv0.d;
                rv.d *= __mprec_tinytens[j];
                if (!rv.d) {
                undfl:
                    rv.d = 0.;
                    ptr->_errno = 34;
                    if (bd0)
                        goto retfree;
                    goto ret;
                }
                (rv .i[1]) = 0;
                (rv .i[0]) = 1;
            }
        }
    }
    bd0 = s2b(ptr, s0, nd0, nd, y);
    for (;;) {
        bd = Balloc(ptr, bd0->_k);
        memcpy((char *)&bd->_sign, (char *)& bd0 ->_sign,  bd0 ->_wds * sizeof(s32) + 2 * sizeof(s32));
        bb = d2b(ptr, rv.d, &bbe, &bbbits);
        bs = i2b(ptr, 1);
        if (e >= 0) {
            bb2 = bb5 = 0;
            bd2 = bd5 = e;
        } else {
            bb2 = bb5 = -e;
            bd2 = bd5 = 0;
        }
        if (bbe >= 0)
            bb2 += bbe;
        else
            bd2 -= bbe;
        bs2 = bb2;
        i = bbe + bbbits - 1;
        if (i < (-1022))
            j = bbe + (53 - (-1022));
        else
            j = 53 + 1 - bbbits;
        bb2 += j;
        bd2 += j;
        i = bb2 < bd2 ? bb2 : bd2;
        if (i > bs2)
            i = bs2;
        if (i > 0) {
            bb2 -= i;
            bd2 -= i;
            bs2 -= i;
        }
        if (bb5 > 0) {
            bs = pow5mult(ptr, bs, bb5);
            bb1 = mult(ptr, bs, bb);
            Bfree(ptr, bb);
            bb = bb1;
        }
        if (bb2 > 0)
            bb = lshift(ptr, bb, bb2);
        if (bd5 > 0)
            bd = pow5mult(ptr, bd, bd5);
        if (bd2 > 0)
            bd = lshift(ptr, bd, bd2);
        if (bs2 > 0)
            bs = lshift(ptr, bs, bs2);
        delta = __mdiff(ptr, bb, bd);
        dsign = delta->_sign;
        delta->_sign = 0;
        i = __mcmp(delta, bs);
        if (i < 0) {
            if (dsign || (rv .i[0]) || (rv .i[1]) & 0xfffff)
                break;
            delta = lshift(ptr, delta, 1);
            if (__mcmp(delta, bs) > 0)
                goto drop_down;
            break;
        }
        if (i == 0) {
            if (dsign) {
                if (((rv .i[1]) & 0xfffff) == 0xfffff && (rv .i[0]) == 0xffffffff) {
                    (rv .i[1]) = ((rv .i[1]) & 0x7ff00000) + 0x100000;
                    (rv .i[0]) = 0;
                    break;
                }
            } else if (!((rv .i[1]) & 0xfffff) && !(rv .i[0])) {
            drop_down:
                L = ((rv .i[1]) & 0x7ff00000) - 0x100000;
                (rv .i[1]) = L | 0xfffff;
                (rv .i[0]) = 0xffffffff;
                break;
            }
            if (!((rv .i[0]) & 1))
                break;
            if (dsign)
                rv.d += ulp(rv.d);
            else {
                rv.d -= ulp(rv.d);
                if (!rv.d)
                    goto undfl;
            }
            break;
        }
        if ((aadj = ratio(delta, bs)) <= 2.) {
            if (dsign)
                aadj = aadj1 = 1.;
            else if ((rv .i[0]) || (rv .i[1]) & 0xfffff) {
                if ((rv .i[0]) == 1 && !(rv .i[1]))
                    goto undfl;
                aadj = 1.;
                aadj1 = -1.;
            } else {
                if (aadj < 2. / 2)
                    aadj = 1. / 2;
                else
                    aadj *= 0.5;
                aadj1 = -aadj;
            }
        } else {
            aadj *= 0.5;
            aadj1 = dsign ? aadj : -aadj;
        }
        y = (rv .i[1]) & 0x7ff00000;
        if (y == 0x100000 * (1024 + 1023 - 1)) {
            rv0.d = rv.d;
            (rv .i[1]) -= 53 * 0x100000;
            adj = aadj1 * ulp(rv.d);
            rv.d += adj;
            if (((rv .i[1]) & 0x7ff00000) >= 0x100000 * (1024 + 1023 - 53)) {
                if ((rv0 .i[1]) == (0xfffff | 0x100000 * (1024 + 1023 - 1)) && (rv0 .i[0]) == 0xffffffff)
                    goto ovfl;
                (rv .i[1]) = (0xfffff | 0x100000 * (1024 + 1023 - 1));
                (rv .i[0]) = 0xffffffff;
                goto cont;
            } else
                (rv .i[1]) += 53 * 0x100000;
        } else {
            if (y <= (53 - 1) * 0x100000 && aadj >= 1.) {
                aadj1 = (double)(s32)(aadj + 0.5);
                if (!dsign)
                    aadj1 = -aadj1;
            }
            adj = aadj1 * ulp(rv.d);
            rv.d += adj;
        }
        z = (rv .i[1]) & 0x7ff00000;
        if (y == z) {
            L = __fixdfdi(aadj);
            aadj -= L;
            if (dsign || (rv .i[0]) || (rv .i[1]) & 0xfffff) {
                if (aadj < .4999999 || aadj > .5000001)
                    break;
            } else if (aadj < .4999999 / 2)
                break;
        }
    cont:
        Bfree(ptr, bb);
        Bfree(ptr, bd);
        Bfree(ptr, bs);
        Bfree(ptr, delta);
    }
retfree:
    Bfree(ptr, bb);
    Bfree(ptr, bd);
    Bfree(ptr, bs);
    Bfree(ptr, bd0);
    Bfree(ptr, delta);
ret:
    if (se)
        *se = (char *)s;
    return sign ? -rv.d : rv.d;
}
