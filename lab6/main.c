#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define TOLERANCE 1e-7

void clearInputBuffer();
int getNumberOfVariabls();
void printMatrix(int n, double **matrix);
void InputMatrix(int n, double **matrix);
void CalculateMatrix(double *X, double *newX, double **matrix, int n, int *iterations);
void prinfResult(double *X, int n, int iterations);
void freeMemory(double *X, double *newX, double **matrix, int n);

int main() {
    do {
    int n = getNumberOfVariabls();

    double **matrix = (double **)malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++) {
        matrix[i] = (double *)malloc((n + 1) * sizeof(double));
    }

    InputMatrix(n, matrix);

    printMatrix(n, matrix);

    int iterations;
    double *X = (double *)malloc(n * sizeof(double));
    double *newX = (double *)malloc(n * sizeof(double));

    CalculateMatrix(X, newX, matrix, n, &iterations);

    prinfResult (X ,n, iterations);

    freeMemory(X, newX, matrix, n);

    printf("\nБажаєте перезапустити програму? (y/n): ");
    } while (getchar() == 'y' || getchar() == 'Y');
    return 0;
}

void clearInputBuffer() {
    while ((getchar()) != '\n');
}

int getNumberOfVariabls() {
    int n;
    printf("Щоб знайти роз'язки системи лінійних алгебраїчних рівнянь потрібно^\n");
    printf("кількість змінних у системі (max 100), коефіцієнти та вектори.\n");
    printf("Введіть кількість змінних у системі: ");
    while (scanf("%d", &n) != 1 || n <= 0 || n > 100 || getchar() != '\n') {
        clearInputBuffer();
        printf("Помилка при введені: введіть ще раз ");
    }
    return n;
}

void InputMatrix(int n, double **matrix) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n + 1; j++) {
            if (j == n) {
                printf("Введіть вільний член рівняння %d | b[%d]: ", i + 1, i + 1);
            } else {
                printf("Введіть коефіцієнт для X%d в рівнянні %d | a[%d][%d]: ", j + 1, i + 1, i + 1, j + 1 );
            }
            while (scanf("%lf", &matrix[i][j]) != 1 || matrix[i][j] > 9999 || matrix[i][j] < -9999 || getchar() != '\n') {
                clearInputBuffer();
                printf("Помилка: Введіть коректне значення. Спробуйте ще: ");
            }

        }
    }
}

void printMatrix(int n, double **matrix) {
    printf("Введена матриця:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%f\t", matrix[i][j]);
        }
        printf("| %f\n", matrix[i][n]);
    }
}

void CalculateMatrix(double *X, double *newX, double **matrix, int n, int *iterations) {
    double *temp;
    temp = (double *)malloc(n * sizeof(double));

    for (*iterations = 0; *iterations < MAX_ITERATIONS; (*iterations)++) {
        for (int i = 0; i < n; i++) {
            temp[i] = matrix[i][n];

            for (int j = 0; j < n; j++) {
                if (j != i) {
                    temp[i] -= matrix[i][j] * X[j];
                }
            }

            if (matrix[i][i] != 0) {
                newX[i] = temp[i] / matrix[i][i];
            } else {
                newX[i] = 0;
            }
        }

        int converged = 1;
        for (int i = 0; i < n; i++) {
            if (fabs(newX[i] - X[i]) > TOLERANCE) {
                converged = 0;
                break;
            }
        }

        for (int i = 0; i < n; i++) {
            X[i] = newX[i];
        }

        if (converged) {
            break;
        }
    }

    free(temp);
}

void prinfResult (double *X ,int n, int iterations) {

    if (iterations < MAX_ITERATIONS) {
        printf("\nРішення знайдено після %d ітерацій:\n", iterations + 1);
        for (int i = 0; i < n; i++) {
            printf("X%d = %.7lf\n", i + 1, X[i]);
        }
    } else {
        printf("\nДосягнуто максимальну кількість ітерацій. Рішення не знайдено.\n");
        printf("Перевірте, чи правильна діагональ матриця.\n");
    }
}

void freeMemory (double *X, double *newX, double **matrix, int n)
{
    free(X);
    free(newX);
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
}

