#include "common.h"

typedef unsigned int USItype;
typedef u64 UDItype;
struct DIstruct { s32 low, high; };
typedef union { struct DIstruct s; s64 ll; } DIunion;
extern const u8 D_00401300[];
s64 func_002A9E30(s64 a, s64 b_) {
    s64 c = 0;
    DIunion uu, vv;
    s64 w;

    uu.ll = a;
    vv.ll = b_;

    if (uu.s.high < 0) {
        c = ~c;
        {     DIunion __w;     DIunion __uu;     __uu.ll = ( uu.ll);     __w.s.low = -__uu.s.low;     __w.s.high = -__uu.s.high - ((USItype) __w.s.low > 0);     (uu.ll) = __w.ll;   };
    }
    if (vv.s.high < 0) {
        c = ~c;
        {     DIunion __w;     DIunion __uu;     __uu.ll = ( vv.ll);     __w.s.low = -__uu.s.low;     __w.s.high = -__uu.s.high - ((USItype) __w.s.low > 0);     (vv.ll) = __w.ll;   };
    }

    {
    UDItype u = uu.ll;
    UDItype v = vv.ll;
    UDItype *rp = 0;
    DIunion ww;
    DIunion nn, dd;
    DIunion rr;
    USItype d0, d1, n0, n1, n2;
    USItype q0, q1;
    USItype b, bm;

    nn.ll = u;
    dd.ll = v;

    d0 = dd.s.low;
    d1 = dd.s.high;
    n0 = nn.s.low;
    n1 = nn.s.high;

    if (d1 == 0) {
        if (d0 > n1) {
            do {     USItype __xr = ( d0);     USItype __a;     if (32 <= 32)       {     __a = __xr < ((USItype)1<<2*8)       ? (__xr < ((USItype)1<<8) ? 0 : 8)       : (__xr < ((USItype)1<<3*8) ?  2*8 : 3*8);       }     else       {         for (__a = 32 - 8; __a > 0; __a -= 8)           if (((__xr >> __a) & 0xff) != 0)             break;       }     (bm) = 32 - (D_00401300[__xr >> __a] + __a);   } while (0);
            if (bm != 0) {
                d0 = d0 << bm;
                n1 = (n1 << bm) | (n0 >> (32 - bm));
                n0 = n0 << bm;
            }
            do {     USItype __d1, __d0, __q1, __q0;     USItype __r1, __r0, __m;     __d1 = ((USItype) ( d0) / (1L << 16));     __d0 = ((USItype) ( d0) % (1L << 16));     __r1 = ( n1) % __d1;     __q1 = ( n1) / __d1;     __m = (USItype) __q1 * __d0;     __r1 = __r1 * (1L << 16) | ((USItype) ( n0) / (1L << 16));     if (__r1 < __m)       {         __q1--, __r1 += ( d0);         if (__r1 >= ( d0))           if (__r1 < __m)             __q1--, __r1 += ( d0);       }     __r1 -= __m;     __r0 = __r1 % __d1;     __q0 = __r1 / __d1;     __m = (USItype) __q0 * __d0;     __r0 = __r0 * (1L << 16) | ((USItype) ( n0) % (1L << 16));     if (__r0 < __m)       {         __q0--, __r0 += ( d0);         if (__r0 >= ( d0))           if (__r0 < __m)             __q0--, __r0 += ( d0);       }     __r0 -= __m;     (q0) = (USItype) (__q1 * (1L << 16) | __q0);     ( n0) = __r0;   } while (0);
            q1 = 0;
        } else {
            if (d0 == 0)
                d0 = 1 / d0;
            do {     USItype __xr = ( d0);     USItype __a;     if (32 <= 32)       {     __a = __xr < ((USItype)1<<2*8)       ? (__xr < ((USItype)1<<8) ? 0 : 8)       : (__xr < ((USItype)1<<3*8) ?  2*8 : 3*8);       }     else       {         for (__a = 32 - 8; __a > 0; __a -= 8)           if (((__xr >> __a) & 0xff) != 0)             break;       }     (bm) = 32 - (D_00401300[__xr >> __a] + __a);   } while (0);
            if (bm == 0) {
                n1 -= d0;
                q1 = 1;
            } else {
                b = 32 - bm;
                d0 = d0 << bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 = n0 << bm;
                do {     USItype __d1, __d0, __q1, __q0;     USItype __r1, __r0, __m;     __d1 = ((USItype) ( d0) / (1L << 16));     __d0 = ((USItype) ( d0) % (1L << 16));     __r1 = ( n2) % __d1;     __q1 = ( n2) / __d1;     __m = (USItype) __q1 * __d0;     __r1 = __r1 * (1L << 16) | ((USItype) ( n1) / (1L << 16));     if (__r1 < __m)       {         __q1--, __r1 += ( d0);         if (__r1 >= ( d0))           if (__r1 < __m)             __q1--, __r1 += ( d0);       }     __r1 -= __m;     __r0 = __r1 % __d1;     __q0 = __r1 / __d1;     __m = (USItype) __q0 * __d0;     __r0 = __r0 * (1L << 16) | ((USItype) ( n1) % (1L << 16));     if (__r0 < __m)       {         __q0--, __r0 += ( d0);         if (__r0 >= ( d0))           if (__r0 < __m)             __q0--, __r0 += ( d0);       }     __r0 -= __m;     (q1) = (USItype) (__q1 * (1L << 16) | __q0);     ( n1) = __r0;   } while (0);
            }
            do {     USItype __d1, __d0, __q1, __q0;     USItype __r1, __r0, __m;     __d1 = ((USItype) ( d0) / (1L << 16));     __d0 = ((USItype) ( d0) % (1L << 16));     __r1 = ( n1) % __d1;     __q1 = ( n1) / __d1;     __m = (USItype) __q1 * __d0;     __r1 = __r1 * (1L << 16) | ((USItype) ( n0) / (1L << 16));     if (__r1 < __m)       {         __q1--, __r1 += ( d0);         if (__r1 >= ( d0))           if (__r1 < __m)             __q1--, __r1 += ( d0);       }     __r1 -= __m;     __r0 = __r1 % __d1;     __q0 = __r1 / __d1;     __m = (USItype) __q0 * __d0;     __r0 = __r0 * (1L << 16) | ((USItype) ( n0) % (1L << 16));     if (__r0 < __m)       {         __q0--, __r0 += ( d0);         if (__r0 >= ( d0))           if (__r0 < __m)             __q0--, __r0 += ( d0);       }     __r0 -= __m;     (q0) = (USItype) (__q1 * (1L << 16) | __q0);     ( n0) = __r0;   } while (0);
        }
        if (rp != 0) {
            rr.s.low = n0 >> bm;
            rr.s.high = 0;
            *rp = rr.ll;
        }
    } else {
        if (d1 > n1) {
            q0 = 0;
            q1 = 0;
            if (rp != 0) {
                rr.s.low = n0;
                rr.s.high = n1;
                *rp = rr.ll;
            }
        } else {
            do {     USItype __xr = ( d1);     USItype __a;     if (32 <= 32)       {     __a = __xr < ((USItype)1<<2*8)       ? (__xr < ((USItype)1<<8) ? 0 : 8)       : (__xr < ((USItype)1<<3*8) ?  2*8 : 3*8);       }     else       {         for (__a = 32 - 8; __a > 0; __a -= 8)           if (((__xr >> __a) & 0xff) != 0)             break;       }     (bm) = 32 - (D_00401300[__xr >> __a] + __a);   } while (0);
            if (bm == 0) {
                if (n1 > d1 || n0 >= d0) {
                    q0 = 1;
                    do {     USItype __x;     __x = ( n0) - ( d0);     (n1) = ( n1) - ( d1) - (__x > ( n0));     ( n0) = __x;   } while (0);
                } else
                    q0 = 0;
                q1 = 0;
                if (rp != 0) {
                    rr.s.low = n0;
                    rr.s.high = n1;
                    *rp = rr.ll;
                }
            } else {
                USItype m1, m0;
                b = 32 - bm;
                d1 = (d1 << bm) | (d0 >> b);
                d0 = d0 << bm;
                n2 = n1 >> b;
                n1 = (n1 << bm) | (n0 >> b);
                n0 = n0 << bm;
                do {     USItype __d1, __d0, __q1, __q0;     USItype __r1, __r0, __m;     __d1 = ((USItype) ( d1) / (1L << 16));     __d0 = ((USItype) ( d1) % (1L << 16));     __r1 = ( n2) % __d1;     __q1 = ( n2) / __d1;     __m = (USItype) __q1 * __d0;     __r1 = __r1 * (1L << 16) | ((USItype) ( n1) / (1L << 16));     if (__r1 < __m)       {         __q1--, __r1 += ( d1);         if (__r1 >= ( d1))           if (__r1 < __m)             __q1--, __r1 += ( d1);       }     __r1 -= __m;     __r0 = __r1 % __d1;     __q0 = __r1 / __d1;     __m = (USItype) __q0 * __d0;     __r0 = __r0 * (1L << 16) | ((USItype) ( n1) % (1L << 16));     if (__r0 < __m)       {         __q0--, __r0 += ( d1);         if (__r0 >= ( d1))           if (__r0 < __m)             __q0--, __r0 += ( d1);       }     __r0 -= __m;     (q0) = (USItype) (__q1 * (1L << 16) | __q0);     ( n1) = __r0;   } while (0);
                __asm__("multu %2,%3" : "=l"((USItype)( m0)), "=h"((USItype)(m1)) : "d"((USItype)( q0)), "d"((USItype)( d0)));
                if (m1 > n1 || (m1 == n1 && m0 > n0)) {
                    q0--;
                    do {     USItype __x;     __x = ( m0) - ( d0);     (m1) = ( m1) - ( d1) - (__x > ( m0));     ( m0) = __x;   } while (0);
                }
                q1 = 0;
                if (rp != 0) {
                    do {     USItype __x;     __x = ( n0) - ( m0);     (n1) = ( n1) - ( m1) - (__x > ( n0));     ( n0) = __x;   } while (0);
                    rr.s.low = (n1 << b) | (n0 >> bm);
                    rr.s.high = n1 >> bm;
                    *rp = rr.ll;
                }
            }
        }
    }
    ww.s.low = q0;
    ww.s.high = q1;
    w = ww.ll;
    }
    if (c)
        {     DIunion __w;     DIunion __uu;     __uu.ll = ( w);     __w.s.low = -__uu.s.low;     __w.s.high = -__uu.s.high - ((USItype) __w.s.low > 0);     (w) = __w.ll;   };

    return w;
}
