/* Encodes a WAV file as one of the game's mono voice streams (the format of
 * GR2.STZ, AUDIO_FORMATS.md), ready for the IOP's stream player.
 *
 *   pack_vag [-n] IN.wav OUT.vag [...more IN OUT pairs]
 *   pack_vag -d IN.vag OUT.wav          (decode, for checking)
 *
 * -n brings the loudness to that of the game's recorded lines (for clips that
 * have not been through the generation's own loudness pass). For each file a
 * line "OUT sectors seconds snr_db" is printed, the signal-to-noise ratio of
 * decoding the result against the resampled input.
 *
 * Build: gcc -O2 -o pack_vag pack_vag.c -lm
 */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RATE 22050
#define SECTOR 2048
#define FRAME 16
#define SPF 28          /* samples a frame */
#define BOUNDARY 128    /* frames a sector */
#define MIN_SECTORS 20  /* no stream of the disc is shorter */
#define LOUDNESS 0.16   /* RMS of the voiced parts, -n */

static const int F0[5] = {0, 60, 115, 98, 122};
static const int F1[5] = {0, 0, -52, -55, -60};

static void die(const char *what, const char *name) {
    fprintf(stderr, "pack_vag: %s: %s\n", name, what);
    exit(1);
}

static void *xmalloc(size_t n) {
    void *p = calloc(1, n ? n : 1);
    if (!p)
        die("out of memory", "");
    return p;
}

static uint8_t *slurp(const char *name, size_t *size) {
    FILE *f = fopen(name, "rb");
    long n;
    uint8_t *data;

    if (!f)
        die("cannot open", name);
    fseek(f, 0, SEEK_END);
    n = ftell(f);
    rewind(f);
    data = xmalloc(n);
    if (fread(data, 1, n, f) != (size_t)n)
        die("cannot read", name);
    fclose(f);
    *size = n;
    return data;
}

static uint32_t le(const uint8_t *p, int n) {
    uint32_t v = 0;
    while (n--)
        v = v << 8 | p[n];
    return v;
}

/* The first channel of a 16-bit or float WAV, -1..1. */
static double *load_wav(const char *name, size_t *count, int *rate) {
    size_t size, pos = 12, i;
    uint8_t *d = slurp(name, &size);
    int code = 0, channels = 0, bits = 0;

    if (size < 12 || memcmp(d, "RIFF", 4) || memcmp(d + 8, "WAVE", 4))
        die("not a WAV file", name);
    while (pos + 8 <= size) {
        size_t n = le(d + pos + 4, 4);
        const uint8_t *body = d + pos + 8;
        int data_chunk = !memcmp(d + pos, "data", 4);

        if (n > size - pos - 8 || (data_chunk && !n))
            n = size - pos - 8;
        if (!memcmp(d + pos, "fmt ", 4) && n >= 16) {
            code = le(body, 2);
            channels = le(body + 2, 2);
            *rate = le(body + 4, 4);
            bits = le(body + 14, 2);
            if (code == 0xFFFE && n >= 26)
                code = le(body + 24, 2);
        } else if (data_chunk && channels) {
            int width = bits / 8;
            double *out;
            if (!((code == 1 && bits == 16) || (code == 3 && bits == 32)) || *rate <= 0)
                die("unsupported WAV encoding", name);
            *count = n / (width * channels);
            out = xmalloc(*count * sizeof *out);
            for (i = 0; i < *count; i++) {
                const uint8_t *s = body + i * width * channels;
                if (code == 1) {
                    out[i] = (int16_t)le(s, 2) / 32768.0;
                } else {
                    float v;
                    memcpy(&v, s, 4);
                    out[i] = isfinite(v) ? v : 0;
                }
            }
            free(d);
            return out;
        }
        pos += 8 + n + n % 2;
    }
    die("no audio", name);
    return NULL;
}

/* Windowed-sinc resampling to RATE, low-passed below the lower Nyquist. */
static double *resample(const double *in, size_t n, int from, size_t *count) {
    double step = (double)from / RATE;
    double cutoff = step > 1 ? 0.94 / step : 0.94; /* of the input Nyquist */
    double reach = 24 / cutoff;
    double *out;
    size_t i;

    if (from == RATE) {
        *count = n;
        out = xmalloc(n * sizeof *out);
        memcpy(out, in, n * sizeof *out);
        return out;
    }
    *count = (size_t)(n / step);
    out = xmalloc(*count * sizeof *out);
    for (i = 0; i < *count; i++) {
        double at = i * step, sum = 0, weights = 0;
        long first = (long)ceil(at - reach), last = (long)floor(at + reach), k;
        for (k = first; k <= last; k++) {
            double x = (k - at) * cutoff;
            double w = 0.42 + 0.5 * cos(M_PI * (k - at) / reach) + 0.08 * cos(2 * M_PI * (k - at) / reach);
            double h = (x == 0 ? 1 : sin(M_PI * x) / (M_PI * x)) * w;
            weights += h;
            if (k >= 0 && k < (long)n)
                sum += in[k] * h;
        }
        out[i] = sum / weights;
    }
    return out;
}

/* One gain so that the parts that are not silence have RMS LOUDNESS, less
 * where the peak would pass -1 dBFS. */
static void normalize(double *s, size_t n) {
    size_t i, j, loud = 0;
    double total = 0, peak = 0, gain;

    for (i = 0; i < n; i += 441) {
        size_t end = i + 441 < n ? i + 441 : n;
        double power = 0;
        for (j = i; j < end; j++) {
            power += s[j] * s[j];
            if (fabs(s[j]) > peak)
                peak = fabs(s[j]);
        }
        if (power / (end - i) > 1e-4) { /* above -40 dBFS */
            total += power;
            loud += end - i;
        }
    }
    if (!loud || peak == 0)
        return;
    gain = LOUDNESS / sqrt(total / loud);
    if (gain * peak > 0.89)
        gain = 0.89 / peak;
    for (i = 0; i < n; i++)
        s[i] *= gain;
}

static int clamp16(int v) {
    return v > 32767 ? 32767 : v < -32768 ? -32768 : v;
}

/* The nibble (signed) that gets closest to target after the prediction. */
static int quantize(int target, int predicted, int up) {
    int residual = target - predicted;
    int q = (residual + (1 << up >> 1)) >> up;
    return q > 7 ? 7 : q < -8 ? -8 : q;
}

typedef struct {
    double error;
    int s1, s2;
    int8_t nibble[SPF];
} Path;

#define WIDTH 8

/* Codes a frame with one filter and shift, keeping the `width` best nibble
 * sequences: a nibble that is not the nearest now can leave the predictor in a
 * better state. */
static double search(const int *x, int filter, int shift, int s1, int s2, int width, Path *best) {
    Path paths[WIDTH], next[WIDTH];
    int up = 12 - shift, count = 1, i, p, d;

    paths[0].error = 0;
    paths[0].s1 = s1;
    paths[0].s2 = s2;
    for (i = 0; i < SPF; i++) {
        int kept = 0;
        for (p = 0; p < count; p++) {
            int predicted = (paths[p].s1 * F0[filter] + paths[p].s2 * F1[filter] + 32) >> 6;
            int q = quantize(x[i], predicted, up);
            for (d = width > 1 ? -1 : 0; d <= (width > 1 ? 1 : 0); d++) {
                int n = q + d, sample, at;
                double error;
                if (n < -8 || n > 7)
                    continue;
                sample = clamp16(n * (1 << up) + predicted);
                error = paths[p].error + (double)(x[i] - sample) * (x[i] - sample);
                if (kept == width && error >= next[kept - 1].error)
                    continue;
                at = kept < width ? kept++ : kept - 1;
                while (at > 0 && next[at - 1].error > error) {
                    next[at] = next[at - 1];
                    at--;
                }
                next[at] = paths[p];
                next[at].error = error;
                next[at].s2 = paths[p].s1;
                next[at].s1 = sample;
                next[at].nibble[i] = n;
            }
        }
        memcpy(paths, next, kept * sizeof *paths);
        count = kept;
    }
    *best = paths[0];
    return paths[0].error;
}

/* Writes the best 16-byte frame for x and advances the decoder state. */
static void encode_frame(const int *x, int *s1, int *s2, uint8_t *out) {
    Path path, best;
    double errors[5][13], best_error = -1;
    int f, sh, i, tries, best_filter = 0, best_shift = 12;

    /* every filter and shift greedily, then a wider search of the best */
    for (f = 0; f < 5; f++)
        for (sh = 0; sh <= 12; sh++)
            errors[f][sh] = search(x, f, sh, *s1, *s2, 1, &path);
    for (tries = 0; tries < 6; tries++) {
        int bf = 0, bs = 0;
        double low = -1;
        for (f = 0; f < 5; f++)
            for (sh = 0; sh <= 12; sh++)
                if (errors[f][sh] >= 0 && (low < 0 || errors[f][sh] < low)) {
                    low = errors[f][sh];
                    bf = f;
                    bs = sh;
                }
        errors[bf][bs] = -1;
        search(x, bf, bs, *s1, *s2, WIDTH, &path);
        if (best_error < 0 || path.error < best_error) {
            best_error = path.error;
            best = path;
            best_filter = bf;
            best_shift = bs;
        }
    }
    out[0] = best_filter << 4 | best_shift;
    for (i = 0; i < SPF; i += 2)
        out[2 + i / 2] = (best.nibble[i] & 15) | (best.nibble[i + 1] & 15) << 4;
    *s1 = best.s1;
    *s2 = best.s2;
}

static void decode_frame(const uint8_t *in, int *s1, int *s2, int *out) {
    int shift = in[0] & 15, filter = in[0] >> 4, i;

    if (shift > 12)
        shift = 9;
    if (filter > 4)
        filter = 4;
    for (i = 0; i < SPF; i++) {
        int n = in[2 + i / 2] >> (i & 1 ? 4 : 0) & 15;
        int sample;
        if (n > 7)
            n -= 16;
        sample = clamp16(n * (1 << (12 - shift)) + ((*s1 * F0[filter] + *s2 * F1[filter] + 32) >> 6));
        out[i] = sample;
        *s2 = *s1;
        *s1 = sample;
    }
}

static void put32(uint8_t *p, uint32_t v) {
    int i;
    for (i = 0; i < 4; i++)
        p[i] = v >> (8 * i);
}

static void encode_file(const char *in, const char *out, int norm) {
    size_t n, samples, frames, ending, data_bytes, sectors, i;
    int rate = 0, s1 = 0, s2 = 0, d1 = 0, d2 = 0, j;
    double *raw = load_wav(in, &n, &rate);
    double *s = resample(raw, n, rate, &samples);
    double signal = 0, noise = 0;
    uint8_t *file;
    FILE *f;

    if (!samples)
        die("no audio", in);
    if (norm)
        normalize(s, samples);
    frames = (samples + SPF - 1) / SPF;
    /* silence to the next sector boundary, where the SPU is told to stop */
    ending = (frames + BOUNDARY - 1) / BOUNDARY * BOUNDARY;
    data_bytes = (samples / SPF + BOUNDARY) * FRAME;
    sectors = 1 + (data_bytes + SECTOR - 1) / SECTOR;
    if (sectors < MIN_SECTORS)
        sectors = MIN_SECTORS;
    file = xmalloc(sectors * SECTOR);
    put32(file + 0x00, 1);
    put32(file + 0x04, RATE);
    put32(file + 0x08, SECTOR);
    put32(file + 0x10, SECTOR);
    put32(file + 0x18, data_bytes);
    put32(file + 0x1C, samples);
    put32(file + 0x20, (uint32_t)((samples * 60ULL + RATE - 1) / RATE));

    for (i = 0; i < (sectors - 1) * BOUNDARY; i++) {
        uint8_t *frame = file + SECTOR + i * FRAME;
        frame[0] = 0x0C;
        frame[1] = i == ending ? 1 : i == ending + 1 ? 7 : 2;
        if (i < frames) {
            int x[SPF], y[SPF];
            for (j = 0; j < SPF; j++) {
                size_t at = i * SPF + j;
                x[j] = at < samples ? clamp16((int)lrint(s[at] * 32767)) : 0;
            }
            encode_frame(x, &s1, &s2, frame);
            decode_frame(frame, &d1, &d2, y);
            for (j = 0; j < SPF && i * SPF + j < samples; j++) {
                signal += (double)x[j] * x[j];
                noise += (double)(x[j] - y[j]) * (x[j] - y[j]);
            }
        }
    }

    f = fopen(out, "wb");
    if (!f || fwrite(file, SECTOR, sectors, f) != sectors || fclose(f))
        die("cannot write", out);
    printf("%s %zu %.3f %.2f\n", out, sectors, (double)samples / RATE,
           noise > 0 && signal > 0 ? 10 * log10(signal / noise) : 99.0);
    free(file);
    free(raw);
    free(s);
}

static void decode_file(const char *in, const char *out) {
    size_t size, samples, i;
    uint8_t *d = slurp(in, &size), head[44] = "RIFF....WAVEfmt ";
    int s1 = 0, s2 = 0, y[SPF], j, rate;
    FILE *f;

    if (size < SECTOR || le(d, 4) != 1)
        die("not a mono stream", in);
    rate = le(d + 4, 4);
    samples = le(d + 0x1C, 4);
    if (SECTOR + (samples + SPF - 1) / SPF * FRAME > size)
        die("truncated stream", in);
    put32(head + 4, 36 + samples * 2);
    put32(head + 16, 16);
    head[20] = head[22] = 1;
    put32(head + 24, rate);
    put32(head + 28, rate * 2);
    head[32] = 2;
    head[34] = 16;
    memcpy(head + 36, "data", 4);
    put32(head + 40, samples * 2);
    f = fopen(out, "wb");
    if (!f)
        die("cannot write", out);
    fwrite(head, 1, sizeof head, f);
    for (i = 0; i < samples; i += SPF) {
        decode_frame(d + SECTOR + i / SPF * FRAME, &s1, &s2, y);
        for (j = 0; j < SPF && i + j < samples; j++) {
            fputc(y[j] & 255, f);
            fputc((y[j] >> 8) & 255, f);
        }
    }
    if (fclose(f))
        die("cannot write", out);
}

int main(int argc, char **argv) {
    int i = 1, norm = 0;

    if (argc == 4 && !strcmp(argv[1], "-d")) {
        decode_file(argv[2], argv[3]);
        return 0;
    }
    if (argc > 1 && !strcmp(argv[1], "-n")) {
        norm = 1;
        i++;
    }
    if (argc - i < 2 || (argc - i) % 2) {
        fprintf(stderr, "usage: pack_vag [-n] IN.wav OUT.vag ... | pack_vag -d IN.vag OUT.wav\n");
        return 2;
    }
    for (; i < argc; i += 2)
        encode_file(argv[i], argv[i + 1], norm);
    return 0;
}
