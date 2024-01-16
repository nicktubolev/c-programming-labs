#include <stdio.h>
#include <math.h>

#define RLS_CIRCUIT 1
#define RCL_CIRCUIT 2
#define R1R2CL_CIRCUIT 3
#define R1R2LC_CIRCUIT 4

typedef struct {
    double re;
    double im;
} complex;

void clearInputBuffer() {
    while ((getchar()) != '\n');
}

double validateInputDouble(double minValue, double maxValue);

int validateInputInt(int minValue, int maxValue);

void getInput(int *contour_number, double *fmin, double *fmax, double *df, double *R, double *L,
              double *C, double *R1, double *R2);

complex divideComplex(complex numerator, complex denominator);

void RLS_circuit(complex *numerator, complex *denominator, double R, double L, double C, double omega);

void RCL_circuit(complex *numerator, complex *denominator, double R, double L, double C, double omega);

void R1R2CL_circuit(complex *numerator, complex *denominator, double R1, double R2, double L, double C, double omega);

void R1R2LC_circuit(complex *numerator, complex *denominator, double R1, double R2, double L, double C, double omega);

int main() {
    char c;
    do {
        double fmin = 0, fmax = 0, df = 0, R = 0, L = 0, C = 0, R1 = 0, R2 = 0;
        double f0 = 0, f = 0, omega = 0;
        complex Z = {0, 0};
        complex numerator = {0, 0};
        complex denominator = {0, 0};
        int contour_number = 0;
        getInput(&contour_number, &fmin, &fmax, &df, &R, &L, &C, &R1, &R2);

        f = fmin;
        while (f <= fmax) {
            omega = 2.0 * M_PI * f;
            switch (contour_number) {
                case RLS_CIRCUIT:
                    RLS_circuit(&numerator, &denominator, R, L, C, omega);
                    Z = divideComplex(numerator, denominator);
                    break;
                case RCL_CIRCUIT:
                    RCL_circuit(&numerator, &denominator, R, L, C, omega);
                    Z = divideComplex(numerator, denominator);
                    break;
                case R1R2CL_CIRCUIT:
                    R1R2CL_circuit(&numerator, &denominator, R1, R2, L, C, omega);
                    Z = divideComplex(numerator, denominator);
                    break;
                case R1R2LC_CIRCUIT:
                    R1R2LC_circuit(&numerator, &denominator, R1, R2, L, C, omega);
                    Z = divideComplex(numerator, denominator);
                    break;
                default:
                    printf("Некоректний вибір контуру\n");
                    break;
            }

            printf("f = %.2f\tZ = %e %c i%e\n", f, Z.re, (Z.im < 0) ? '-' : '+', fabs(Z.im));
            f = f + df;
        }

        f0 = 1.0 / (2.0 * M_PI * (sqrt(L * C)));
        printf("\nf0 = %e\n", f0);
        printf("\nБажаєте перезапустити програму? (y/n): ");
        c = (char)getchar();
    } while (c == 'y' || c == 'Y');
    return 0;
}


double validateInputDouble(double minValue, double maxValue) {
    double value;
    while (scanf("%lf", &value) != 1 || value <= minValue || value >= maxValue || getchar() != '\n') {
        clearInputBuffer();
        printf("Помилка при введені: введіть ще раз ");
    }
    return value;
}

int validateInputInt(int minValue, int maxValue) {
    int value;
    while (scanf("%d", &value) != 1 || value < minValue || value > maxValue || getchar() != '\n') {
        clearInputBuffer();
        printf("Помилка при введені: введіть ще раз ");
    }
    return value;
}

complex divideComplex(complex numerator, complex denominator) {
    complex result;

    double c_plus_d = denominator.re * denominator.re + denominator.im * denominator.im;
    result.re = (numerator.re * denominator.re + numerator.im * denominator.im) / (c_plus_d);
    result.im = (numerator.im * denominator.re - numerator.re * denominator.im) / (c_plus_d);

    return result;
}

void getInput(int *contour_number, double *fmin, double *fmax, double *df, double *R, double *L,
              double *C, double *R1, double *R2) {
    printf("Щоб обчислити комплексний опір заданого коливального контуру\nв залежності від частоти "
           "струму виберіть контур та введіть потрібні значення.\n");
    printf("Введіть виберіть контур (від 1 до 4)\n1. RLC\n2. RCL\n3. R1R2CL\n4. R1R2LC\n");
    *contour_number = validateInputInt(1, 4);

    if (*contour_number == RLS_CIRCUIT || *contour_number == RCL_CIRCUIT) {
        printf("Введіть значення R (Ом): ");
        *R = validateInputDouble(-1000, 1000);

    } else {
        printf("Введіть значення R1 (Ом): ");
        *R1 = validateInputDouble(-1000, 1000);
        printf("Введіть значення R2 (Ом): ");
        *R2 = validateInputDouble(-1000, 1000);
    }

    printf("Введіть значення L (мГн): ");
    *L = validateInputDouble(-1000, 1000);

    printf("Введіть значення C (мкФ): ");
    *C = validateInputDouble(-1000, 1000);

    printf("Введіть мінімальне значення частоти fmin (Гц): ");
    *fmin = validateInputDouble(-1000, 1000);

    printf("Введіть максимальне значення частоти fmax (Гц): ");
    *fmax = validateInputDouble(-1000, 1000);

    printf("Введіть крок зміни частоти df (Гц): ");
    *df = validateInputDouble(-1000, 1000);
    printf("\n");

}

void RLS_circuit(complex *numerator, complex *denominator, double R, double L, double C, double omega) {
    numerator->re = L / C;
    numerator->im = -R / (omega * C);
    denominator->re = R;
    denominator->im = omega * L - (1.0 / (omega * C));
}

void RCL_circuit(complex *numerator, complex *denominator, double R, double L, double C, double omega) {
    numerator->re = L / C;
    numerator->im = -R / (omega * C);
    denominator->re = R;
    denominator->im = omega * L - (1.0 / (omega * C));
}

void R1R2CL_circuit(complex *numerator, complex *denominator, double R1, double R2, double L, double C, double omega) {
    numerator->re = R1 * R2;
    numerator->im = R1 * (omega * L - 1.0 / (omega * C));
    denominator->re = R1 + R2;
    denominator->im = omega * L - (1.0 / (omega * C));
}

void R1R2LC_circuit(complex *numerator, complex *denominator, double R1, double R2, double L, double C, double omega) {
    numerator->re = R1 * R2 + L / C;
    numerator->im = (omega * L * R1 - R2 / (omega * C));
    denominator->re = R1 + R2;
    denominator->im = omega * L - 1.0 / (omega * C);
}

