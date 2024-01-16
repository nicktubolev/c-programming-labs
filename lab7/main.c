#include <stdio.h>
#include <math.h>

#define PRECISION 1e-7
#define MAX_ITERATIONS 100

void clearInputBuffer() {
    while ((getchar()) != '\n');
}

double function_cos_sin(double t, double x) {
    return cos(t / x) - 2.0 * sin(1.0/ x) + 1 / x;
}

double derivative_cos_sin(double t, double x) {
    return ((t * sin(t / x) + 2.0 * cos(1.0 / x)) / (x * x) - 1.0 / (x * x));
}

double function_sin_cos(double t, double x) {
    return sin(log(x)) - cos(log(x)) + t * log(x);
}

double derivative_sin_cos(double t, double x) {
    return (sin(log(x)) + cos(log(x))) / x + t / x;
}

double bisection_method (double (*func)(double, double), double t, double a, double b, double epsilon);

double newton_method (double (*func)(double, double), double (*derivative)(double, double), double t,
                      double b, double epsilon);

void print_result(double result, double a, double b);

double validateInputDouble (double minValue, double maxValue);

int validateInputInt (int minValue, int maxValue);

void getInput(double *t, double *a, double *b ,int *selected_method, int *function_number );

int main() {
    char c;
    do {
    double t = 0, a = 0, b = 0;
    double result1 = 0, result2 = 0;
    int selected_method = 0;
    int function_number = 0;

    getInput(&t, &a, &b, &selected_method, &function_number);


    switch (selected_method) {
        case 1:
            switch(function_number) {
                case 1:
                    result1 = bisection_method(function_cos_sin, t, a, b, PRECISION);
                    print_result(result1, a, b);
                    break;
                case 2:
                    result2 = bisection_method(function_sin_cos, t, a, b, PRECISION);
                    print_result(result2,  a, b);
                    break;
                default:
                    printf("Некоректний вибір функції\n");
                    break;
            }
            break;
        case 2:
            switch(function_number) {
                case 1:
                    result1 = newton_method(function_cos_sin, derivative_cos_sin, t , b, PRECISION);
                    print_result(result1, a, b);
                    break;
                case 2:
                    result2 = newton_method(function_sin_cos, derivative_sin_cos, t, b, PRECISION);
                    print_result(result2,  a, b);
                    break;
                default:
                    printf("Некоректний вибір функції\n");
                    break;
            }
            break;
        default:
            printf("Некоректний вибір методу\n");
            break;
    }

    printf("\nБажаєте перезапустити програму? (y/n): ");
    c = getchar();
    } while (c == 'y' || c == 'Y');
    return 0;
}

double validateInputDouble (double minValue, double maxValue) {
    double value;
    while(scanf("%lf", &value) != 1 || value <= minValue || value >= maxValue || getchar() != '\n') {
        clearInputBuffer();
        printf("Помилка при введені: введіть ще раз ");
    }
    return value;
}

int validateInputInt (int minValue, int maxValue) {
    int value;
    while(scanf("%d", &value) != 1 || value < minValue || value > maxValue || getchar() != '\n') {
        clearInputBuffer();
        printf("Помилка при введені: введіть ще раз ");
    }
    return value;
}

void getInput(double *t, double *a, double *b ,int *selected_method, int *function_number ) {
    printf("Щоб знайти корені нелінійних рівнянь на заданому проміжку за заданим методом і функцією,\n");
    printf("потрібно ввести: значення t, проміжок та вибрати: метод, функцію\n");
    printf("Введіть значення t: ");
    *t = validateInputDouble(-100, 100);

    printf("Введіть початкове значення інтервалу [a, b] для методу половинного ділення a: ");
    *a = validateInputDouble(-100, 100);

    printf("Введіть кінцеве значення інтервалу [a, b] ля методу половинного ділення b: ");
    *b = validateInputDouble(-100, 100);

    while (*a > *b) {
        printf("Помилка: початок не можу бути меншим за кінець\n");
        printf("Введіть ще раз b ");
        *b = validateInputDouble(-100, 100);
    }

    printf("Виберіть метод (1 - метод половинного ділення, 2 - метод Ньютона): ");
    *selected_method = validateInputInt(1,2);

    printf("Виберіть функцію:\n1: cos(t / x) - 2 * sin(1 / x) + 1 / x\n2: sin(log(x)) - cos(log(x)) + t * log(x)\n");
    *function_number = validateInputInt(1,2);
}

double bisection_method (double (*func)(double, double), double t, double a, double b, double epsilon) {
    double x;
    while (fabs(b - a) > epsilon) {
        x = (a + b) / 2;
        if (func(t, x) == 0) {
            return x;
        } else if (func(t, x) * func(t, a) < 0) {
            b = x;
        } else {
            a = x;
        }
    }
        return (a + b) / 2;
}

double newton_method (double (*func)(double, double), double (*derivative)(double, double), double t,
                      double b, double epsilon) {
    double x = b;
    int count = 0;
    while (fabs(func(t, x)) > epsilon) {
        x = x - func(t, x) / derivative(t, x);
         count++;
         if (count > MAX_ITERATIONS) {
             break;
         }
    }
    return x;
}

void print_result(double result, double a, double b) {

    if (result < a || result >= fabs(b - MAX_ITERATIONS*b*PRECISION)) {
        printf("Обраний метод не може знайти корені або коренів на заданому проміжку немає");
    } else {
        printf("Результат: %.7lf\n", result);
    }
}