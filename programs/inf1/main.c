#define _POSIX_C_SOURCE 199309L

#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <stdalign.h>
#include <immintrin.h>

#define SIZE 204800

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

int main() {
	alignas(32) int a[SIZE];
	alignas(32) int b[SIZE];
	alignas(32) int c[SIZE];
	alignas(32) int r_avx[SIZE];

	for (size_t i = 0; i < SIZE; i++) {
		a[i] = (int)i;
		b[i] = (int)(i * 2);
	}

	struct timespec start, end;

	clock_gettime(CLOCK_MONOTONIC, &start);

	for (int i = 0; i < SIZE; i++) {
		c[i] = a[i] + b[i];
	}
	clock_gettime(CLOCK_MONOTONIC, &end);
	double time_scalar = ((end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec));
	printf("Скалярное сложение: %.0f [ns]\n", time_scalar);
	
	clock_gettime(CLOCK_MONOTONIC, &start);
	size_t i = 0;
	for (; i <= SIZE - 8; i += 8) {
		__m256i va = _mm256_load_si256((const __m256i*)&a[i]);
		__m256i vb = _mm256_load_si256((const __m256i*)&b[i]);
		__m256i vr = _mm256_add_epi32(va, vb);
		_mm256_store_si256((__m256i*)&c[i], vr);
	}
	clock_gettime(CLOCK_MONOTONIC, &end);
	double time_avx = ((end.tv_sec - start.tv_sec) * 1e9 + (end.tv_nsec - start.tv_nsec));
	printf("AVX-256 сложение:  %.0f [ns]\n", time_avx);
	

	return 0;
}
