// TASK 2

#include <stdio.h>
#include <stdbool.h>

void bubbleSort(double arr[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        int swapped = 0;
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                double temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = 1;
            }
        }
        if (swapped == 0)
            break;
    }
}

bool validateInput(int n) {
    if (n <= 0) {
        printf("Помилка: к-ть елементів має бути > 0\n");
        return false;
    }
    return true;
}
void clearInputBuffer() {
    while ((getchar()) != '\n');
}

int getNumberOfElements() {
    int n;
    do {
        printf("Введіть кількість елементів масиву: ");
        while (scanf("%d", &n) != 1 || getchar() != '\n') {
                clearInputBuffer();
            printf("Помилка при введені: введіть кількість елементів масиву ще раз: ");
        }

    } while (!validateInput(n));
    return n;
}

int main() {
    char c;
    do {
    printf("Щоб посортувати масив, введіть к-ть елементів та елементи масиву (округлюються до 6 знаків)\n");
    int n = getNumberOfElements();

    double arr[n];
    printf("Введіть елементи масиву:\n");
    for (int i = 0; i < n; i++) {
        printf("Елемент %d: ", i + 1);
        while (scanf("%lf", &arr[i]) != 1 || getchar() != '\n')  {

            clearInputBuffer();
            printf("Помилка при введені. Введіть елемент масиву ще раз: ");
        }
    }
    bubbleSort(arr, n);

    printf("Впорядкований масив:\n");
        for (int i = 0; i < n; i++) {
            printf("%lf\n", arr[i]);
        }
            printf("\nБажаєте перезапустити програму? (y/n): ");
            c = getchar();
    } while (c == 'Y' || c == 'y');
    return 0;
}


