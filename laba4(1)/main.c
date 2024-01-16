// TASK 1

#include <stdio.h>
#include <math.h>

void clearInputBuffer() {
    while ((getchar()) != '\n');
}

double sin_taylor(double x, double epsilon) {
    double result = 0;
    int n = 1;

    x = x * M_PI / 180.0;

    double delta = x;
    double sinx = x;
    while (fabs(delta) >= epsilon) {
        delta *= (-x * x) / ((n + 1) * (n + 2));
        sinx += delta;
        n += 2;
    }

    result = sinx;
    return result;
}

int main() {
    double epsilon = 0;
    int start = 0, end = 0;
    int precision = 0;
    int k = 0;
    char c;
    do {
    printf("Для обрахунку синуса потрібні такі значення:\n"
           "точність (від 1 до 15), початкове і кінцеве значення діапазону (ціле), крок\n");

    printf("Введіть точність: ");
    while(scanf("%d", &precision) != 1 || getchar() != '\n' || precision > 15 || precision < 0) {
        clearInputBuffer();
        printf("Помилка: введіть число від 1 до 15:\n ");
    }

    printf("Введіть початкове значення діапазону: ");
    while(scanf("%d", &start) != 1 || getchar() != '\n') {
        clearInputBuffer();
        printf("Помилка: значення має бути цілим числом. Введіть ще раз:\n ");
    }

    printf("Введіть кінцеве значення діапазону: ");
    while(scanf("%d", &end) != 1 || getchar() != '\n') {
        clearInputBuffer();
        printf("Помилка: значення має бути цілим числом і старт більше енд. Введіть ще раз:\n ");
    }

    epsilon = pow(10, -precision);

    if (start < end ) {
        printf("Введіть додатній крок: ");
        while(scanf("%d", &k) != 1 || getchar() != '\n' || k == 0 || k < 0 ) {
            clearInputBuffer();
            printf("Помилка: крок повинен бути додатнім числом. Введіть ще раз:\n ");
        }
    }
    else {
        printf("Введіть від'ємний крок: ");
        while (scanf("%d", &k) != 1 || getchar() != '\n' || k == 0 || k > 0) {
            clearInputBuffer();
            printf("Помилка: крок повинен бути від'ємним числом. Введіть ще раз:\n ");
        }

    }
    printf( "---x---\t   ---sinx----\t   ---sin(Taylor)---\t   ---sinx - sin(Taylor)---\n");

    if (k < 0) {
        for (int i = start; i >= end; i = i + k) {
            double degree = i * M_PI / 180.0;
            double sin_taylor_value = sin_taylor(i, epsilon);
            double sin_real_value = sin(degree);
            double difference = sin_real_value - sin_taylor_value;
            printf("   %d \t   %.*lf \t    %.*lf    \t\t    %.*e\n", i, precision, sin_real_value, precision,
                   sin_taylor_value, 15, difference);
        }
    } else {
        for (int i = start; i <= end; i = i + k) {
            double degree = i * M_PI / 180.0;
            double sin_taylor_value = sin_taylor(i, epsilon);
            double sin_real_value = sin(degree);
            double difference = sin_real_value - sin_taylor_value;
            printf("   %d \t   %.*lf \t    %.*lf    \t\t    %.*e\n", i, precision, sin_real_value, precision,
                   sin_taylor_value, 15, difference);
        }
     }
        printf("\nБажаєте перезапустити програму? (y/n): ");
        c = getchar();
    } while (c == 'Y' || c == 'y');
    return 0;
}





