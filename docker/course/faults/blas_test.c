/* NOT A FAULT: checks that OpenBLAS is installed and gives the same answers as
 * hand-written loops, using the calls from Reading 33-2 and Homework 9. */
#include <math.h>
#include <stdio.h>

#include <cblas.h>

#define N 3

int main(void)
{
	const double a[N * N] = { 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 10.0 };
	const double b[N * N] = { 2.0, 0.0, 1.0, 1.0, 3.0, 0.0, 0.0, 1.0, 4.0 };
	const double x[N] = { 1.0, -1.0, 2.0 };
	double c[N * N] = { 0.0 };
	double y[N] = { 0.0 };
	double worst = 0.0;

	cblas_dgemm(CblasRowMajor, CblasNoTrans, CblasNoTrans, N, N, N,
		1.0, a, N, b, N, 0.0, c, N);
	cblas_dgemv(CblasRowMajor, CblasNoTrans, N, N, 1.0, a, N, x, 1, 0.0, y, 1);

	for (int i = 0; i < N; ++i) {
		double row = 0.0;
		for (int j = 0; j < N; ++j) {
			double sum = 0.0;
			for (int k = 0; k < N; ++k) {
				sum += a[i * N + k] * b[k * N + j];
			}
			worst = fmax(worst, fabs(sum - c[i * N + j]));
			row += a[i * N + j] * x[j];
		}
		worst = fmax(worst, fabs(row - y[i]));
	}

	printf("cblas_dgemm and cblas_dgemv %s (largest difference %.1e)\n",
		worst <= 1e-12 ? "match" : "DO NOT match", worst);
	return worst <= 1e-12 ? 0 : 1;
}
