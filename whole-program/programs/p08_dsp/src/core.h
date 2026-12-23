#ifndef DSP_CORE_H
#define DSP_CORE_H

#include <stddef.h>
#include <stdint.h>

int16_t dsp_sat16(int64_t v);

/* FIR: out[n] = sat16(round((sum_{k} taps[k]*x[n-k]) / 2^15)),
 * x[j] = 0 for j < 0. */
void dsp_fir(const int16_t *taps, int ntaps, const int16_t *in, size_t n, int16_t *out);

/* IIR: y[n] = sat16(round((b0*x[n] + b1*x[n-1] + b2*x[n-2]
 *                          - a1*y[n-1] - a2*y[n-2]) / 2^15)) */
void dsp_iir(int16_t a1, int16_t a2, int16_t b0, int16_t b1, int16_t b2,
             const int16_t *in, size_t n, int16_t *out);

/* In-place radix-2 Q15 FFT. n power of two, 2..1024.
 * re/im are n-element arrays; input samples are loaded into re, im is zeroed. */
void dsp_fft(int n, const int16_t *in, int32_t *re, int32_t *im);

#endif
