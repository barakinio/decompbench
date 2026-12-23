#include "core.h"

#include <math.h>

#define DSP_PI 3.14159265358979323846
#define DSP_Q15_ROUND 16384

int16_t dsp_sat16(int64_t v)
{
    if (v > 32767) return 32767;
    if (v < -32768) return -32768;
    return (int16_t)v;
}

static int64_t floor_shr(int64_t v, unsigned s)
{
    if (v >= 0) {
        return v >> s;
    }
    return -(((-v) + (((int64_t)1 << s) - 1)) >> s);
}

static int64_t round_q15(int64_t acc)
{
    return floor_shr(acc + DSP_Q15_ROUND, 15);
}

void dsp_fir(const int16_t *taps, int ntaps, const int16_t *in, size_t n, int16_t *out)
{
    size_t i;
    int k;

    for (i = 0; i < n; ++i) {
        int64_t acc = 0;
        for (k = 0; k < ntaps; ++k) {
            if ((size_t)k <= i) {
                acc += (int64_t)taps[k] * (int64_t)in[i - (size_t)k];
            }
        }
        out[i] = dsp_sat16(round_q15(acc));
    }
}

void dsp_iir(int16_t a1, int16_t a2, int16_t b0, int16_t b1, int16_t b2,
             const int16_t *in, size_t n, int16_t *out)
{
    int16_t x1 = 0, x2 = 0, y1 = 0, y2 = 0;
    size_t i;

    for (i = 0; i < n; ++i) {
        int16_t x0 = in[i];
        int64_t acc = (int64_t)b0 * (int64_t)x0
                    + (int64_t)b1 * (int64_t)x1
                    + (int64_t)b2 * (int64_t)x2
                    - (int64_t)a1 * (int64_t)y1
                    - (int64_t)a2 * (int64_t)y2;
        int16_t y0 = dsp_sat16(round_q15(acc));

        out[i] = y0;
        x2 = x1;
        x1 = x0;
        y2 = y1;
        y1 = y0;
    }
}

void dsp_fft(int n, const int16_t *in, int32_t *re, int32_t *im)
{
    int32_t wr[512], wi[512];
    int i, j, len, k, half, step;

    for (k = 0; k < n / 2; ++k) {
        double ang = -2.0 * DSP_PI * (double)k / (double)n;
        wr[k] = (int32_t)llround(cos(ang) * 32768.0);
        wi[k] = (int32_t)llround(sin(ang) * 32768.0);
    }

    for (i = 0; i < n; ++i) {
        re[i] = (int32_t)in[i];
        im[i] = 0;
    }

    /* bit-reversal permutation */
    j = 0;
    for (i = 0; i < n; ++i) {
        if (i < j) {
            int32_t tr = re[i]; re[i] = re[j]; re[j] = tr;
            {
                int32_t ti = im[i]; im[i] = im[j]; im[j] = ti;
            }
        }
        {
            int bit = n >> 1;
            while (bit != 0 && (j & bit) != 0) {
                j ^= bit;
                bit >>= 1;
            }
            j ^= bit;
        }
    }

    for (len = 2; len <= n; len <<= 1) {
        half = len >> 1;
        step = n / len;
        for (i = 0; i < n; i += len) {
            for (j = 0; j < half; ++j) {
                int a = i + j;
                int b = a + half;
                int32_t w_r = wr[j * step];
                int32_t w_i = wi[j * step];
                int64_t tr = (int64_t)re[b] * (int64_t)w_r - (int64_t)im[b] * (int64_t)w_i;
                int64_t ti = (int64_t)re[b] * (int64_t)w_i + (int64_t)im[b] * (int64_t)w_r;
                int32_t vr = (int32_t)round_q15(tr);
                int32_t vi = (int32_t)round_q15(ti);
                int32_t ur = re[a];
                int32_t ui = im[a];

                re[a] = (int32_t)floor_shr((int64_t)ur + (int64_t)vr, 1);
                im[a] = (int32_t)floor_shr((int64_t)ui + (int64_t)vi, 1);
                re[b] = (int32_t)floor_shr((int64_t)ur - (int64_t)vr, 1);
                im[b] = (int32_t)floor_shr((int64_t)ui - (int64_t)vi, 1);
            }
        }
    }
}
