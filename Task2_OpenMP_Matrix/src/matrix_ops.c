#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <math.h>

int **AllocateMatrix(int rows, int cols) {
    int **M = malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        M[i] = malloc(cols * sizeof(int));
    }
    return M;
}

void FreeMatrix(int **M, int rows) {
    for (int i = 0; i < rows; i++) {
        free(M[i]);
    }
    free(M);
}

void PrintMatrix(FILE *out, int **M, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            fprintf(out, "%d", M[i][j]);
            if (j < cols - 1) fprintf(out, ",");
        }
        fprintf(out, "\n");
    }
}

void PrintDoubleMatrix(FILE *out, double **M, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (isnan(M[i][j])) fprintf(out, "NaN");
            else fprintf(out, "%.2f", M[i][j]);

            if (j < cols - 1) fprintf(out, ",");
        }
        fprintf(out, "\n");
    }
}

double **AllocateDoubleMatrix(int rows, int cols) {
    double **M = malloc(rows * sizeof(double *));
    for (int i = 0; i < rows; i++) {
        M[i] = malloc(cols * sizeof(double));
    }
    return M;
}

void FreeDoubleMatrix(double **M, int rows) {
    for (int i = 0; i < rows; i++) {
        free(M[i]);
    }
    free(M);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <thread_count>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) {
        printf("Error: Cannot open input file.\n");
        return 1;
    }

    FILE *out = fopen("6CS005_Portfolio/Task2_OpenMP_Matrix/output/results.txt", "w");
    if (!out) {
        printf("Error: Cannot open output file.\n");
        fclose(f);
        return 1;
    }

    int threadCount = atoi(argv[2]);
    if (threadCount <= 0) {
        printf("Error: Invalid thread count.\n");
        fclose(f);
        fclose(out);
        return 1;
    }

    omp_set_num_threads(threadCount);

    int pairNumber = 1;

    while (1) {
        int r1, c1, r2, c2;

        if (fscanf(f, "%d %d", &r1, &c1) != 2) break;

        int **A = AllocateMatrix(r1, c1);

        for (int i = 0; i < r1; i++) {
            for (int j = 0; j < c1; j++) {
                fscanf(f, "%d", &A[i][j]);
            }
        }

        if (fscanf(f, "%d %d", &r2, &c2) != 2) {
            fprintf(out, "Error: Matrix B header missing.\n");
            FreeMatrix(A, r1);
            break;
        }

        int **B = AllocateMatrix(r2, c2);

        for (int i = 0; i < r2; i++) {
            for (int j = 0; j < c2; j++) {
                fscanf(f, "%d", &B[i][j]);
            }
        }

        fprintf(out, "\n==============================\n");
        fprintf(out, "Matrix Pair %d\n", pairNumber);
        fprintf(out, "==============================\n");

        if (r1 == r2 && c1 == c2) {
            int **Add = AllocateMatrix(r1, c1);

            #pragma omp parallel for
            for (int i = 0; i < r1; i++) {
                for (int j = 0; j < c1; j++) {
                    Add[i][j] = A[i][j] + B[i][j];
                }
            }

            fprintf(out, "\nAddition - %d,%d\n", r1, c1);
            PrintMatrix(out, Add, r1, c1);
            FreeMatrix(Add, r1);
        } else {
            fprintf(out, "\nAddition cannot be done - different size\n");
        }

        if (r1 == r2 && c1 == c2) {
            int **Sub = AllocateMatrix(r1, c1);

            #pragma omp parallel for
            for (int i = 0; i < r1; i++) {
                for (int j = 0; j < c1; j++) {
                    Sub[i][j] = A[i][j] - B[i][j];
                }
            }

            fprintf(out, "\nSubtraction - %d,%d\n", r1, c1);
            PrintMatrix(out, Sub, r1, c1);
            FreeMatrix(Sub, r1);
        } else {
            fprintf(out, "\nSubtraction cannot be done - different size\n");
        }

        if (r1 == r2 && c1 == c2) {
            int **ElemMul = AllocateMatrix(r1, c1);

            #pragma omp parallel for
            for (int i = 0; i < r1; i++) {
                for (int j = 0; j < c1; j++) {
                    ElemMul[i][j] = A[i][j] * B[i][j];
                }
            }

            fprintf(out, "\nElement-wise Multiplication - %d,%d\n", r1, c1);
            PrintMatrix(out, ElemMul, r1, c1);
            FreeMatrix(ElemMul, r1);
        } else {
            fprintf(out, "\nElement-wise multiplication cannot be done - different size\n");
        }

        if (r1 == r2 && c1 == c2) {
            double **ElemDiv = AllocateDoubleMatrix(r1, c1);

            #pragma omp parallel for
            for (int i = 0; i < r1; i++) {
                for (int j = 0; j < c1; j++) {
                    if (B[i][j] == 0)
                        ElemDiv[i][j] = NAN;
                    else
                        ElemDiv[i][j] = (double)A[i][j] / B[i][j];
                }
            }

            fprintf(out, "\nElement-wise Division - %d,%d\n", r1, c1);
            PrintDoubleMatrix(out, ElemDiv, r1, c1);
            FreeDoubleMatrix(ElemDiv, r1);
        } else {
            fprintf(out, "\nElement-wise division cannot be done - different size\n");
        }

        int **TA = AllocateMatrix(c1, r1);

        #pragma omp parallel for
        for (int i = 0; i < r1; i++) {
            for (int j = 0; j < c1; j++) {
                TA[j][i] = A[i][j];
            }
        }

        fprintf(out, "\nTranspose A - %d,%d\n", c1, r1);
        PrintMatrix(out, TA, c1, r1);
        FreeMatrix(TA, c1);

        int **TB = AllocateMatrix(c2, r2);

        #pragma omp parallel for
        for (int i = 0; i < r2; i++) {
            for (int j = 0; j < c2; j++) {
                TB[j][i] = B[i][j];
            }
        }

        fprintf(out, "\nTranspose B - %d,%d\n", c2, r2);
        PrintMatrix(out, TB, c2, r2);
        FreeMatrix(TB, c2);

        if (c1 == r2) {
            int **Mul = AllocateMatrix(r1, c2);

            #pragma omp parallel for
            for (int i = 0; i < r1; i++) {
                for (int j = 0; j < c2; j++) {
                    Mul[i][j] = 0;
                    for (int k = 0; k < c1; k++) {
                        Mul[i][j] += A[i][k] * B[k][j];
                    }
                }
            }

            fprintf(out, "\nMatrix Multiplication - %d,%d\n", r1, c2);
            PrintMatrix(out, Mul, r1, c2);
            FreeMatrix(Mul, r1);
        } else {
            fprintf(out, "\nMatrix multiplication cannot be done - incompatible dimensions\n");
        }

        FreeMatrix(A, r1);
        FreeMatrix(B, r2);

        pairNumber++;
    }

    fclose(f);
    fclose(out);

    printf("Task 2 completed. Check results.txt\n");
    return 0;
}
