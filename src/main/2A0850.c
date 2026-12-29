/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"
#pragma oldas

struct _reent;
void Bfree(void *, void *);
char *_dtoa_r(struct _reent *, double, s32, s32, s32 *, s32 *, char **);
s32 hi0bits(u32);
typedef struct _Bigint {
    struct _Bigint *_next;
    s32 _k, _maxwds, _sign, _wds;
    u32 _x[1];
} _Bigint;
struct _reent {
    u8 pad0[0x40];
    _Bigint *_result;
    s32 _result_k;
};
union double_union {
    double d;
    u32 i[2];
};
extern const double __mprec_tens[];
extern const double __mprec_bigtens[];
double dpdiv(double, double);
s32 quorem(_Bigint *, _Bigint *);
_Bigint *Balloc(struct _reent *, s32);
_Bigint *multadd(struct _reent *, _Bigint *, s32, s32);
_Bigint *i2b(struct _reent *, s32);
_Bigint *mult(struct _reent *, _Bigint *, _Bigint *);
_Bigint *pow5mult(struct _reent *, _Bigint *, s32);
_Bigint *lshift(struct _reent *, _Bigint *, s32);
s32 __mcmp(_Bigint *, _Bigint *);
_Bigint *__mdiff(struct _reent *, _Bigint *, _Bigint *);
_Bigint *d2b(struct _reent *, double, s32 *, s32 *);
void *memcpy(void *, const void *, u32);
char *_dtoa_r(struct _reent *ptr, double _d, s32 mode, s32 ndigits, s32 *decpt, s32 *sign, char **rve) {
    s32 bbits, b2, b5, be, dig, i, ieps, ilim, ilim0, ilim1, j, j1, k, k0, k_check, leftright, m2, m5, s2, s5, spec_case, try_quick;
    union double_union d, d2, eps;
    s32 L;
    s32 denorm;
    u32 x;
    _Bigint *b, *b1, *delta, *mlo, *mhi, *S;
    double ds;
    char *s, *s0;

    d.d = _d;

    if (ptr->_result) {
        ptr->_result->_k = ptr->_result_k;
        ptr->_result->_maxwds = 1 << ptr->_result_k;
        Bfree(ptr, ptr->_result);
        ptr->_result = 0;
    }

    if ((d .i[1]) & 0x80000000) {
        *sign = 1;
        (d .i[1]) &= ~0x80000000;
    } else
        *sign = 0;

    if (((d .i[1]) & 0x7ff00000) == 0x7ff00000) {
        *decpt = 9999;
        s = !(d .i[0]) && !((d .i[1]) & 0xfffff) ? STR_00400F00 : STR_00400F10;
        if (rve)
            *rve = s[3] ? s + 8 : s + 3;
        return s;
    }
    if (!d.d) {
        *decpt = 1;
        s = STR_00400F18;
        if (rve)
            *rve = s + 1;
        return s;
    }

    b = d2b(ptr, d.d, &be, &bbits);
    if ((i = (s32)((d .i[1]) >> 20 & (0x7ff00000 >> 20))) != 0) {
        d2.d = d.d;
        (d2 .i[1]) &= 0xfffff;
        (d2 .i[1]) |= 0x3ff00000;

        i -= 1023;
        denorm = 0;
    } else {
        i = bbits + be + (1023 + (53 - 1) - 1);
        x = i > 32 ? (d .i[1]) << (64 - i) | (d .i[0]) >> (i - 32) : (d .i[0]) << (32 - i);
        d2.d = x;
        (d2 .i[1]) -= 31 * 0x100000;
        i -= (1023 + (53 - 1) - 1) + 1;
        denorm = 1;
    }
    ds = (d2.d - 1.5) * 0.289529654602168 + 0.1760912590558 + i * 0.301029995663981;
    k = (s32)ds;
    if (ds < 0. && ds != k)
        k--;
    k_check = 1;
    if (k >= 0 && k <= 22) {
        if (d.d < __mprec_tens[k])
            k--;
        k_check = 0;
    }
    j = bbits - i - 1;
    if (j >= 0) {
        b2 = 0;
        s2 = j;
    } else {
        b2 = -j;
        s2 = 0;
    }
    if (k >= 0) {
        b5 = 0;
        s5 = k;
        s2 += k;
    } else {
        b2 -= k;
        b5 = -k;
        s5 = 0;
    }
    if (mode < 0 || mode > 9)
        mode = 0;
    try_quick = 1;
    if (mode > 5) {
        mode -= 4;
        try_quick = 0;
    }
    leftright = 1;
    switch (mode) {
    case 0:
    case 1:
        ilim = ilim1 = -1;
        i = 18;
        ndigits = 0;
        break;
    case 2:
        leftright = 0;
    case 4:
        if (ndigits <= 0)
            ndigits = 1;
        ilim = ilim1 = i = ndigits;
        break;
    case 3:
        leftright = 0;
    case 5:
        i = ndigits + k + 1;
        ilim = i;
        ilim1 = i - 1;
        if (i <= 0)
            i = 1;
    }
    j = sizeof(u32);
    for (ptr->_result_k = 0; sizeof(_Bigint) - sizeof(u32) + j <= i; j <<= 1)
        ptr->_result_k++;
    ptr->_result = Balloc(ptr, ptr->_result_k);
    s = s0 = (char *)ptr->_result;

    if (ilim >= 0 && ilim <= 14 && try_quick) {
        i = 0;
        d2.d = d.d;
        k0 = k;
        ilim0 = ilim;
        ieps = 2;
        if (k > 0) {
            ds = __mprec_tens[k & 0xf];
            j = k >> 4;
            if (j & 0x10) {
                j &= 0x10 - 1;
                d.d = dpdiv(d.d, __mprec_bigtens[5 - 1]);
                ieps++;
            }
            for (; j; j >>= 1, i++)
                if (j & 1) {
                    ieps++;
                    ds *= __mprec_bigtens[i];
                }
            d.d = dpdiv(d.d, ds);
        } else if ((j1 = -k) != 0) {
            d.d *= __mprec_tens[j1 & 0xf];
            for (j = j1 >> 4; j; j >>= 1, i++)
                if (j & 1) {
                    ieps++;
                    d.d *= __mprec_bigtens[i];
                }
        }
        if (k_check && d.d < 1. && ilim > 0) {
            if (ilim1 <= 0)
                goto fast_failed;
            ilim = ilim1;
            k--;
            d.d *= 10.;
            ieps++;
        }
        eps.d = ieps * d.d + 7.;
        (eps .i[1]) -= (53 - 1) * 0x100000;
        if (ilim == 0) {
            S = mhi = 0;
            d.d -= 5.;
            if (d.d > eps.d)
                goto one_digit;
            if (d.d < -eps.d)
                goto no_digits;
            goto fast_failed;
        }
        if (leftright) {
            eps.d = dpdiv(0.5, __mprec_tens[ilim - 1]) - eps.d;
            for (i = 0;;) {
                L = d.d;
                d.d -= L;
                *s++ = '0' + (s32)L;
                if (d.d < eps.d)
                    goto ret1;
                if (1. - d.d < eps.d)
                    goto bump_up;
                if (++i >= ilim)
                    break;
                eps.d *= 10.;
                d.d *= 10.;
            }
        } else {
            eps.d *= __mprec_tens[ilim - 1];
            for (i = 1;; i++, d.d *= 10.) {
                L = d.d;
                d.d -= L;
                *s++ = '0' + (s32)L;
                if (i == ilim) {
                    if (d.d > 0.5 + eps.d)
                        goto bump_up;
                    else if (d.d < 0.5 - eps.d) {
                        while (*--s == '0')
                            ;
                        s++;
                        goto ret1;
                    }
                    break;
                }
            }
        }
    fast_failed:
        s = s0;
        d.d = d2.d;
        k = k0;
        ilim = ilim0;
    }

    if (be >= 0 && k <= 14) {
        ds = __mprec_tens[k];
        if (ndigits < 0 && ilim <= 0) {
            S = mhi = 0;
            if (ilim < 0 || d.d <= 5 * ds)
                goto no_digits;
            goto one_digit;
        }
        for (i = 1;; i++) {
            L = dpdiv(d.d, ds);
            d.d -= L * ds;
            *s++ = '0' + (s32)L;
            if (i == ilim) {
                d.d += d.d;
                if (d.d > ds || (d.d == ds && L & 1)) {
                bump_up:
                    while (*--s == '9')
                        if (s == s0) {
                            k++;
                            *s = '0';
                            break;
                        }
                    ++*s++;
                }
                break;
            }
            if (!(d.d *= 10.))
                break;
        }
        goto ret1;
    }

    m2 = b2;
    m5 = b5;
    mhi = mlo = 0;
    if (leftright) {
        if (mode < 2) {
            i = denorm ? be + (1023 + (53 - 1) - 1 + 1) : 1 + 53 - bbits;
        } else {
            j = ilim - 1;
            if (m5 >= j)
                m5 -= j;
            else {
                s5 += j -= m5;
                b5 += j;
                m5 = 0;
            }
            if ((i = ilim) < 0) {
                m2 -= i;
                i = 0;
            }
        }
        b2 += i;
        s2 += i;
        mhi = i2b(ptr, 1);
    }
    if (m2 > 0 && s2 > 0) {
        i = m2 < s2 ? m2 : s2;
        b2 -= i;
        m2 -= i;
        s2 -= i;
    }
    if (b5 > 0) {
        if (leftright) {
            if (m5 > 0) {
                mhi = pow5mult(ptr, mhi, m5);
                b1 = mult(ptr, mhi, b);
                Bfree(ptr, b);
                b = b1;
            }
            if ((j = b5 - m5) != 0)
                b = pow5mult(ptr, b, j);
        } else
            b = pow5mult(ptr, b, b5);
    }
    S = i2b(ptr, 1);
    if (s5 > 0)
        S = pow5mult(ptr, S, s5);

    if (mode < 2) {
        if (!(d .i[0]) && !((d .i[1]) & 0xfffff) && (d .i[1]) & 0x7ff00000) {
            b2 += 1;
            s2 += 1;
            spec_case = 1;
        } else
            spec_case = 0;
    }

    if ((i = ((s5 ? 32 - hi0bits(S->_x[S->_wds - 1]) : 1) + s2) & 0x1f) != 0)
        i = 32 - i;
    if (i > 4) {
        i -= 4;
        b2 += i;
        m2 += i;
        s2 += i;
    } else if (i < 4) {
        i += 28;
        b2 += i;
        m2 += i;
        s2 += i;
    }
    if (b2 > 0)
        b = lshift(ptr, b, b2);
    if (s2 > 0)
        S = lshift(ptr, S, s2);
    if (k_check) {
        if (__mcmp(b, S) < 0) {
            k--;
            b = multadd(ptr, b, 10, 0);
            if (leftright)
                mhi = multadd(ptr, mhi, 10, 0);
            ilim = ilim1;
        }
    }
    if (ilim <= 0 && mode > 2) {
        if (ilim < 0 || __mcmp(b, S = multadd(ptr, S, 5, 0)) <= 0) {
        no_digits:
            k = -1 - ndigits;
            goto ret;
        }
    one_digit:
        *s++ = '1';
        k++;
        goto ret;
    }
    if (leftright) {
        if (m2 > 0)
            mhi = lshift(ptr, mhi, m2);

        mlo = mhi;
        if (spec_case) {
            mhi = Balloc(ptr, mhi->_k);
            memcpy((char *)&mhi->_sign, (char *)& mlo->_sign, mlo->_wds * sizeof(s32) + 2 * sizeof(s32));
            mhi = lshift(ptr, mhi, 1);
        }

        for (i = 1;; i++) {
            dig = quorem(b, S) + '0';
            j = __mcmp(b, mlo);
            delta = __mdiff(ptr, S, mhi);
            j1 = delta->_sign ? 1 : __mcmp(b, delta);
            Bfree(ptr, delta);
            if (j1 == 0 && !mode && !((d .i[0]) & 1)) {
                if (dig == '9')
                    goto round_9_up;
                if (j > 0)
                    dig++;
                *s++ = dig;
                goto ret;
            }
            if (j < 0 || (j == 0 && !mode && !((d .i[0]) & 1))) {
                if (j1 > 0) {
                    b = lshift(ptr, b, 1);
                    j1 = __mcmp(b, S);
                    if ((j1 > 0 || (j1 == 0 && dig & 1)) && ++dig == '9' + 1)
                        goto round_9_up;
                }
                *s++ = dig;
                goto ret;
            }
            if (j1 > 0) {
                if (dig == '9') {
                round_9_up:
                    *s++ = '9';
                    goto roundoff;
                }
                *s++ = dig + 1;
                goto ret;
            }
            *s++ = dig;
            if (i == ilim)
                break;
            b = multadd(ptr, b, 10, 0);
            if (mlo == mhi)
                mlo = mhi = multadd(ptr, mhi, 10, 0);
            else {
                mlo = multadd(ptr, mlo, 10, 0);
                mhi = multadd(ptr, mhi, 10, 0);
            }
        }
    } else
        for (i = 1;; i++) {
            *s++ = dig = quorem(b, S) + '0';
            if (i >= ilim)
                break;
            b = multadd(ptr, b, 10, 0);
        }

    b = lshift(ptr, b, 1);
    j = __mcmp(b, S);
    if (j > 0 || (j == 0 && dig & 1)) {
    roundoff:
        while (*--s == '9')
            if (s == s0) {
                k++;
                *s++ = '1';
                goto ret;
            }
        ++*s++;
    } else {
        while (*--s == '0')
            ;
        s++;
    }
ret:
    Bfree(ptr, S);
    if (mhi) {
        if (mlo && mlo != mhi)
            Bfree(ptr, mlo);
        Bfree(ptr, mhi);
    }
ret1:
    Bfree(ptr, b);
    *s = 0;
    *decpt = k + 1;
    if (rve)
        *rve = s;
    return s0;
}
