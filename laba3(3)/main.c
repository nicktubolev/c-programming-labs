#include <stdio.h>
#include <math.h>
#include <complex.h>

void clearInputBuffer() {
    while ((getchar()) != '\n');
}

int main() {
    char restart;
    int result;

    do {
    double a = 0, b = 0, c = 0;
        printf("Щоб порахувати корені кубічного\nрівнняння  x3 + ax2 + bx + c = 0,\nвведіть a, b, c – коефіцієнти рівняння ");
        printf("\nВведіть коефіцієнт a: ");
        result = scanf("%lf", &a);
        clearInputBuffer();
        if (result != 1) {
            printf("Помилка: введіть правильне значення для a.\n");
            continue;
        }

        printf("Введіть коефіцієнт b: ");
        result = scanf("%lf", &b);
        clearInputBuffer();
        if (result != 1) {
            printf("Помилка: введіть правильне значення для b.\n");
            continue;
        }

        printf("Введіть коефіцієнт c: ");
        result = scanf("%lf", &c);
        clearInputBuffer();
        if (result != 1) {
            printf("Помилка: введіть правильне значення для c.\n");
            continue;
        }
        double y1 = 0;
        double complex y2 = 0;
        double complex y3 = 0;

        double p = b - (pow(a,2)) / 3.0;
        double q = 2.0 * (pow(a,3)) / 27.0 - (a * b) / 3.0 + c;
        double  discriminant = (pow(p,3)) / 27.0 + (pow(q,2)) / 4.0;
        printf("discriminant = %lf\n", discriminant);
        printf("q = %lf\n", q);
        printf("p = %lf\n", p);


     if (discriminant > 0 ) {
            double u = cbrt(-q / 2.0 + sqrt(discriminant));
            double v = cbrt(-q / 2.0 - sqrt(discriminant));
            double A = cbrt((-q / 2.0) + sqrt(discriminant)) + cbrt((-q / 2.0) - sqrt(discriminant));
            double B = 0;

            y1 = A - (a / (3.0));
            y2 = -((A + B) / 2.0) - (a / (3.0)) + (I * sqrt(3) * (u - v) / 2.0);
            y3 = -((A + B) / 2.0) - (a / (3.0)) + (I * sqrt(3) * (u - v) / 2.0);


         printf("Розв'язки рівняння:\n");
         printf("y1 = %lf\n", y1);
         printf("y2 = %lf + %.2lfi\n",creal(y2), cimag(y2));
         printf("y3 = %lf - %.2lfi \n", creal(y3), cimag(y3));
    } else if (p == q) {
        y1 = 0;
        printf("Розв'язки рівняння:\n");
        printf("y = %lf\n", y1);

    } else if (discriminant == 0) {
        y1 = 3 * q / p;
        y2 = -3 * q / (2 * p);
        y3 = y2;

        printf("Розв'язки рівняння:\n");
        printf("y1 = %lf\n", y1);
        printf("y2 = %lf\n", y2);
        printf("y3 = %lf\n", y3);

    } else {
        double r = sqrt(-pow(p, 3) / 27.0);
        double fi = acos(-q / (2.0 * r));
        y1 = 2.0 * cbrt(r) * cos(fi / 3.0) - a / 3.0;
        y2 = 2.0 * cbrt(r) * cos((fi + 2.0 * M_PI) / 3.0) - a / 3.0;
        y3 = 2.0 * cbrt(r) * cos((fi + 4.0 * M_PI) / 3.0) - a / 3.0;

        printf("Розв'язки рівняння:\n");
        printf("y1 = %lf\n", creal(y1));
        printf("y2 = %lf\n",y2);
        printf("y3 = %lf\n",y3);

    }
        printf("Бажаєте продовжити (y/n)? ");
        restart = getchar();
    } while (restart == 'y' || restart == 'Y');
    return 0;
}























