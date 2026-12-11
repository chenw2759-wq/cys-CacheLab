/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int ii, jj, k;

    int c00, c01, c02, c03;
    int c10, c11, c12, c13;
    int c20, c21, c22, c23;

    int a0, a1, a2, b;

    if (M == 32 && N == 32) {
        /* 主体：3 行 × 4 列 */
        for (ii = 0; ii < 30; ii += 3) {
            for (jj = 0; jj < 32; jj += 4) {
                c00 = c01 = c02 = c03 = 0;
                c10 = c11 = c12 = c13 = 0;
                c20 = c21 = c22 = c23 = 0;

                for (k = 0; k < 32; k++) {
                    a0 = A[ii][k];
                    a1 = A[ii + 1][k];
                    a2 = A[ii + 2][k];

                    b = B[k][jj];
                    c00 += a0 * b;
                    c10 += a1 * b;
                    c20 += a2 * b;

                    b = B[k][jj + 1];
                    c01 += a0 * b;
                    c11 += a1 * b;
                    c21 += a2 * b;

                    b = B[k][jj + 2];
                    c02 += a0 * b;
                    c12 += a1 * b;
                    c22 += a2 * b;

                    b = B[k][jj + 3];
                    c03 += a0 * b;
                    c13 += a1 * b;
                    c23 += a2 * b;
                }

                C[ii][jj]     = c00;
                C[ii][jj + 1] = c01;
                C[ii][jj + 2] = c02;
                C[ii][jj + 3] = c03;

                C[ii + 1][jj]     = c10;
                C[ii + 1][jj + 1] = c11;
                C[ii + 1][jj + 2] = c12;
                C[ii + 1][jj + 3] = c13;

                C[ii + 2][jj]     = c20;
                C[ii + 2][jj + 1] = c21;
                C[ii + 2][jj + 2] = c22;
                C[ii + 2][jj + 3] = c23;
            }
        }

        /* 剩余两行 */
        for (ii = 30; ii < 32; ii += 2) {
            for (jj = 0; jj < 32; jj += 4) {
                c00 = c01 = c02 = c03 = 0;
                c10 = c11 = c12 = c13 = 0;

                for (k = 0; k < 32; k++) {
                    a0 = A[ii][k];
                    a1 = A[ii + 1][k];

                    b = B[k][jj];
                    c00 += a0 * b;
                    c10 += a1 * b;

                    b = B[k][jj + 1];
                    c01 += a0 * b;
                    c11 += a1 * b;

                    b = B[k][jj + 2];
                    c02 += a0 * b;
                    c12 += a1 * b;

                    b = B[k][jj + 3];
                    c03 += a0 * b;
                    c13 += a1 * b;
                }

                C[ii][jj]     = c00;
                C[ii][jj + 1] = c01;
                C[ii][jj + 2] = c02;
                C[ii][jj + 3] = c03;

                C[ii + 1][jj]     = c10;
                C[ii + 1][jj + 1] = c11;
                C[ii + 1][jj + 2] = c12;
                C[ii + 1][jj + 3] = c13;
            }
        }
    }
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
