/* SPDX-License-Identifier: MIT */
#include <stdint.h>
#include <stdio.h>

uint32_t kernel_avx2(const int32_t *a, const int32_t *b, int32_t *out, int n);

static uint32_t kernel_scalar(const int32_t *a, const int32_t *b, int32_t *out, int n) {
    uint32_t acc = 0;
    for (int i = 0; i < n; i++) {
        uint32_t s = (uint32_t)a[i] + (uint32_t)b[i];
        int32_t d = (int32_t)(s * 3u - (uint32_t)(a[i] >> 2));
        uint32_t bv = (uint32_t)b[i];
        uint32_t sw = (bv >> 24) | ((bv >> 8) & 0xff00u) | ((bv << 8) & 0xff0000u) | (bv << 24);
        int32_t x = (int32_t)((uint32_t)d ^ sw);
        int32_t sh = (int32_t)((uint32_t)a[i] << 1);
        int32_t mx = x > sh ? x : sh;
        out[i] = mx;
        acc += (uint32_t)mx;
    }
    return acc;
}

#define N 4096
static int32_t a[N], b[N], o1[N], o2[N];

static int simd_ok(void) {
    uint32_t st = 12345u;
    for (int i = 0; i < N; i++) {
        st = st * 1103515245u + 12345u; a[i] = (int32_t)st;
        st = st * 1103515245u + 12345u; b[i] = (int32_t)st;
    }
    a[0] = INT32_MIN; b[0] = -1; a[1] = INT32_MAX; b[1] = INT32_MAX; a[2] = 0; b[2] = 0;
    uint32_t r1 = kernel_avx2(a, b, o1, N);
    uint32_t r2 = kernel_scalar(a, b, o2, N);
    int same = r1 == r2;
    for (int i = 0; i < N; i++) same &= o1[i] == o2[i];
    printf("simd=%08x scalar=%08x %s\n", r1, r2, same ? "match" : "MISMATCH");
    return same ? 0 : 1;
}

#include <time.h>

/* The time of day as the program stores it. The branch y2038-bug makes this int32_t. */
typedef int64_t stored_time;

/* A date written by the program must not lie before 2026. */
static int clock_ok(void) {
    stored_time t = (stored_time)time(NULL);
    printf("clock stored=%lld %s\n", (long long)t, t >= 1767225600 ? "ok" : "BEFORE 2026");
    return t >= 1767225600; /* 2026-01-01T00:00:00Z */
}

int main(void) {
    int s = simd_ok(), c = clock_ok();
    return s && c ? 0 : 1;
}
