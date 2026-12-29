/* Paths the occasions move along: built from points, resampled linearly or as splines. */
#pragma cc 991111-01
#include "common.h"
#include "field_mappath.h"
#include "field_chr.h"
#include "slots.h"

typedef struct {
    f32 *x;
    f32 *y;
    f32 *z;
    f32 *step;
} PieceIn;

typedef struct {
    f32 *x;
    f32 *y;
    f32 *z;
} PieceOut;

extern MapPathWork *mapPathWork;
extern MapPathNode *fldPathNodeData;
extern s32 mapPathCtrlCount;
extern s32 mapPathPointCount;
extern f32 *mapSplineSecondDeriv[3];
extern f32 *mapSplineStepLengths;
extern f32 *mapSplineTriUpper;
extern f32 *mapSplineTriDiag;

s32 MapPathStoreBig(void);
s32 MapPathStoreSmall(void);
void MapPathTessellate(void);
s32 MapPathSplineResample(f32 **in, f32 **out, s32 n);
s32 MapPathLinearResample(PieceIn *in, PieceOut *out, s32 n);
void MapSplineSolve(s32 h, f32 *y, s32 n, f32 *m);
void MapSplineStepLengths(s32 h, f32 **y, s32 n, f32 **m, s32 unused);
f32 MapSplineEval(s32 h, f32 *y, s32 n, f32 *m, s32 x);

/* Builds a path's points and stores them: the slot, with 0x10000 for a big
 * one, or -1. */
s32 MapPathBuild(FldPath *path) {
    s32 i;
    s32 r;
    MapPathNode *p;

    i = 0;
    mapPathCtrlCount = path->nodeCount;
    if (path->nodeCount > 0) {
        do {
            p = &fldPathNodeData[path->nodeStart + i];
            mapPathWork->x[i] = p->x;
            mapPathWork->y[i] = p->y;
            mapPathWork->z[i] = p->z;
            mapPathWork->step[i] = p->step;
            mapPathWork->type[i] = p->type;
            i++;
        } while (i < mapPathCtrlCount);
    }
    MapPathTessellate();
    mapPathCtrlCount = 0;
    if ((u32)(mapPathPointCount - 1) >= 0x220) return -1;
    if (mapPathPointCount < 0x41) {
        r = MapPathStoreSmall();
        if (r < 0) {
            r = MapPathStoreBig();
            if (r < 0) return -1;
            r |= 0x10000;
        }
    } else {
        r = MapPathStoreBig();
        if (r < 0) return -1;
        r |= 0x10000;
    }
    return r;
}

/* Keeps the built points in a free small slot. */
s32 MapPathStoreSmall(void) {
    s32 i;
    s32 slot;
    s32 ret;

    slot = -1;
    if ((u32)(mapPathPointCount - 1) >= 0x40) {
        return -2;
    }
    for (i = 0; i < 8; i++) {
        if (mapPathWork->smallUsed[i] == 0) {
            slot = i;
            break;
        }
    }
    ret = -1;
    if (slot != -1) {
        mapPathWork->smallUsed[slot] = mapPathPointCount;
        for (i = 0; i < mapPathPointCount; i++) {
            mapPathWork->small[slot].x[i] = mapPathWork->px[i];
            mapPathWork->small[slot].y[i] = mapPathWork->py[i];
            mapPathWork->small[slot].z[i] = mapPathWork->pz[i];
        }
        ret = slot;
    }
    return ret;
}

/* The same in a big one. */
s32 MapPathStoreBig(void) {
    s32 i;
    s32 slot;
    s32 ret;

    slot = -1;
    if ((u32)(mapPathPointCount - 1) >= 0x220) {
        return -2;
    }
    for (i = 0; i < 8; i++) {
        if (mapPathWork->bigUsed[i] == 0) {
            slot = i;
            break;
        }
    }
    ret = -1;
    if (slot != -1) {
        mapPathWork->bigUsed[slot] = mapPathPointCount;
        for (i = 0; i < mapPathPointCount; i++) {
            mapPathWork->big[slot].x[i] = mapPathWork->px[i];
            mapPathWork->big[slot].y[i] = mapPathWork->py[i];
            mapPathWork->big[slot].z[i] = mapPathWork->pz[i];
        }
        ret = slot;
    }
    return ret;
}

/* Makes the points of the path piece by piece: a run of nodes of one type. */
void MapPathTessellate(void) {
    PieceIn si;
    PieceOut so;
    MapPathWork *w;
    s32 i;
    s32 out;
    s32 n;
    s32 type;
    s32 j;

    i = 0;
    out = 0;
    while (i < mapPathCtrlCount) {
        if (i == mapPathCtrlCount - 1) {
            mapPathWork->px[out] = mapPathWork->x[i];
            mapPathWork->py[out] = mapPathWork->y[i];
            mapPathWork->pz[out] = mapPathWork->z[i];
            out++;
            break;
        }
        w = mapPathWork;
        si.x = &w->x[i];
        si.y = &w->y[i];
        si.z = &w->z[i];
        si.step = &w->step[i];
        so.x = &w->px[out];
        so.y = &w->py[out];
        so.z = &w->pz[out];
        i++;
        type = (s32)w->type[i];
        i++;
        n = 2;
        while (i < mapPathCtrlCount && type == (s32)mapPathWork->type[i]) {
            type = (s32)mapPathWork->type[i];
            i++;
            n++;
        }
        if (type == MAP_PATH_POINTS) {
            for (j = 0; j < n; j++) {
                so.x[j] = si.x[j];
                so.y[j] = si.y[j];
                so.z[j] = si.z[j];
            }
            out += n;
        } else {
            if (type == MAP_PATH_LINEAR || n < 3) {
                out += MapPathLinearResample(&si, &so, n) / 3;
            } else {
                out += MapPathSplineResample(&si, &so, n) / 3;
            }
        }
        if (i >= mapPathCtrlCount) break;
        i--;
        out--;
    }
    mapPathPointCount = out;
}

/* Spaces the points of a path evenly along its spline. */
s32 MapPathSplineResample(f32 **in, f32 **out, s32 n) {
    f32 v[3];
    f32 sum;
    f32 pos;
    s32 i;
    s32 j;
    s32 k;
    s32 nm1;
    s32 seg;
    s32 step;
    s32 cnt;
    s32 w;
    s32 o;

    sum = 0.0f;
    for (i = 0; i < n; i++) {
        sum += in[3][i];
    }
    nm1 = n - 1;
    seg = sum / n;
    if (seg == 0) {
        seg++;
    }
    step = 0;
    for (j = 0; j < nm1; j++) {
        v[0] = in[0][j + 1] - in[0][j];
        v[1] = in[1][j + 1] - in[1][j];
        v[2] = in[2][j + 1] - in[2][j];
        v[0] = sqrtf(((v[0] * v[0]) + (v[1] * v[1])) + (v[2] * v[2]));
        if (step < v[0]) {
            step = v[0];
        }
    }
    step = (step * 10) / seg;
    if (step == 0) {
        step = seg * 10;
    }
    for (i = 0; i < 3; i++) {
        MapSplineSolve(step, in[i], n, mapSplineSecondDeriv[i]);
    }
    MapSplineStepLengths(step, in, n, mapSplineSecondDeriv, 0);
    o = 0;
    for (i = 0; i < nm1; i++) {
        pos = 0.0f;
        w = 0;
        v[0] = 0.0f;
        for (j = 0; j < step; j++) {
            v[0] += mapSplineStepLengths[(i * step) + j];
        }
        cnt = v[0] / in[3][i];
        if ((o + 3) > 0x660) {
            return o;
        }
        for (k = 0; k < 3; k++) {
            out[k][o / 3] = in[k][i];
            o++;
        }
        for (j = 1; j < cnt; j++) {
            if ((o + 3) > 0x660) {
                return o;
            }
            for (; w < step; w++) {
                f32 target = j * (v[0] / cnt);
                double before = target;
                double after = pos;

                if (after < 0.0) {
                    after = 0.0 - after;
                }
                before = before - after;
                if (before < 0.0) {
                    before = 0.0 - before;
                }
                after = pos + mapSplineStepLengths[(i * step) + w] - target;
                if (after < 0.0) {
                    after = 0.0 - after;
                }
                if (before < after) {
                    break;
                }
                pos += mapSplineStepLengths[(i * step) + w];
            }
            for (k = 0; k < 3; k++) {
                out[k][o / 3] = MapSplineEval(step, in[k], n, mapSplineSecondDeriv[k], (i * step) + w);
                o++;
            }
        }
    }
    if ((o + 3) > 0x660) {
        return o;
    }
    for (k = 0; k < 3; k++) {
        out[k][o / 3] = in[k][i];
        o++;
    }
    return o;
}

/* A cubic spline with knots h apart: its value at x. */
f32 MapSplineEval(s32 h, f32 *y, s32 n, f32 *m, s32 x) {
    s32 k = (x + h) / h;
    f32 hh = h * h;
    f32 a = k * h - x;
    f32 b = x - (k - 1) * h;
    f32 m0 = m[k - 1];
    f32 m1 = m[k];

    return (m0 * a * a * a + m1 * b * b * b + (y[k - 1] * 6.0 - hh * m0) * a + (y[k] * 6.0 - hh * m1) * b) / (h * 6.0);
}

/* The slope of a cubic spline at x. */
f32 MapSplineEvalDeriv(s32 h, f32 *y, s32 n, f32 *m, s32 x) {
    s32 k = (x + h) / h;
    f32 hh = h * h;
    s32 a = k * h - x;
    s32 b = x - (k - 1) * h;
    f32 a2 = a * a;
    f32 b2 = b * b;
#define m0 m[k - 1]
#define m1 m[k]

    return (m0 * (hh - a2 * 3.0) + m1 * (b2 * 3.0 - hh) + (y[k] - y[k - 1]) * 6.0) / (h * 6.0);
}

/* The area under a cubic spline's piece around x. */
f32 MapSplineSegIntegral(s32 h, f32 *y, s32 n, f32 *m, s32 x) {
    s32 k = (x + h) / h;
    f32 hh = h * h;

    return h * ((y[k] + y[k - 1]) - hh * (m[k - 1] + m[k]) * 0.0833333333) * 0.5;
}

/* The length of each step of a spline, for moving along it at a set speed.
 * matching quirk: unused is never read; the one caller passes 0, and the disc
 * sets that fifth argument register before the call. */
void MapSplineStepLengths(s32 h, f32 **y, s32 n, f32 **m, s32 unused) {
    f32 px, py, pz;
    f32 x, yy, z;
    f32 dx, dy, dz;
    f32 d;
    s32 i;

    px = MapSplineEval(h, y[0], n, m[0], 0);
    py = MapSplineEval(h, y[1], n, m[1], 0);
    pz = MapSplineEval(h, y[2], n, m[2], 0);
    for (i = 0; i < (n - 1) * h; i++) {
        if (i != (n - 1) * h - 1) {
            x = MapSplineEval(h, y[0], n, m[0], i + 1);
            yy = MapSplineEval(h, y[1], n, m[1], i + 1);
            z = MapSplineEval(h, y[2], n, m[2], i + 1);
        } else {
            x = y[0][n - 1];
            yy = y[1][n - 1];
            z = y[2][n - 1];
        }
        dx = x - px;
        dy = yy - py;
        dz = z - pz;
        d = sqrtf(dx * dx + dy * dy + dz * dz);
        mapSplineStepLengths[i] = d;
        px = x;
        py = yy;
        pz = z;
    }
}

/* Solves for the second derivatives of a cubic spline with knots h apart. */
void MapSplineSolve(s32 h, f32 *y, s32 n, f32 *m) {
    s32 i;
    f32 r;

    n--;
    for (i = 1; i < n; i++) {
        m[i] = ((y[i + 1] - y[i]) / ((double)h * h) - (y[i] - y[i - 1]) / ((double)h * h)) * 6.0;
        mapSplineTriUpper[i] = 1.0f;
        mapSplineTriDiag[i] = 4.0f;
    }
    mapSplineTriDiag[n] = 1.0f;
    mapSplineTriUpper[n] = 1.0f;
    m[n] = 0.0f;
    mapSplineTriDiag[n - 1] += 1.0;
    mapSplineTriUpper[1] /= mapSplineTriDiag[1];
    m[1] /= mapSplineTriDiag[1];
    for (i = 2; i <= n; i++) {
        r = 1.0 / (mapSplineTriDiag[i] - mapSplineTriUpper[i - 1]);
        mapSplineTriUpper[i] *= r;
        m[i] = (m[i] - m[i - 1]) * r;
    }
    for (i = n - 1; i > 0; i--) {
        m[i] -= m[i + 1] * mapSplineTriUpper[i];
    }
    m[0] = 0.0f;
    m[n] = 0.0f;
}

/* Spaces the points of a path evenly along its straight pieces. */
s32 MapPathLinearResample(PieceIn *in, PieceOut *out, s32 n) {
    s32 i;
    s32 j;
    s32 k;
    s32 cnt;
    f32 px;
    f32 py;
    f32 pz;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 d;
    f32 st;
    j = 0;
    px = in->x[0];
    py = in->y[0];
    pz = in->z[0];
    for (i = 0; i < (n - 1); i++) {
        st = in->step[i];
        out->x[j] = px;
        out->y[j] = py;
        out->z[j] = pz;
        j++;
        if (j >= 0x220) {
            j--;
            break;
        }
        dx = in->x[i + 1] - px;
        dy = in->y[i + 1] - py;
        dz = in->z[i + 1] - pz;
        d = sqrtf(((dx * dx) + (dy * dy)) + (dz * dz)) / st;
        if (d < 1.0f) {
            d = 1.0f;
        }
        dx = dx / d;
        dy = dy / d;
        dz = dz / d;
        if (d >= 1.0) {
            cnt = ((s32) (d + 0.5)) + 1;
            for (k = 1; k < cnt; k++) {
                out->x[j] = px + (dx * k);
                out->y[j] = py + (dy * k);
                out->z[j] = pz + (dz * k);
                j++;
                if (j >= 0x220) {
                    break;
                }
            }
        } else {
            out->x[j] = in->x[i + 1];
            out->y[j] = in->y[i + 1];
            out->z[j] = in->z[i + 1];
            j++;
        }
        j--;
        px = out->x[j];
        py = out->y[j];
        pz = out->z[j];
    }
    out->x[j] = in->x[n - 1];
    out->y[j] = in->y[n - 1];
    out->z[j] = in->z[n - 1];
    j++;
    return j * 3;
}
