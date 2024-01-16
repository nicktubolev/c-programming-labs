#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 100

void sort(char **mass, int num);
void clearInputBuffer();
int getNumberOfStrings();

int main() {
    char buffer[BUFFER_SIZE];
    do {
        char **strings;
        printf("Щоб посортувати рядки потрібно кількість рядків (max 100)"
               " та сам рядок (max к-ть символів 99)\n");
        int n = getNumberOfStrings();
        strings = malloc(n * sizeof(char *));
        if (strings == NULL) {
            printf("Помилка під час виділення пам'яті для масиву вказівників.\n");
            return 1;
        }

        for (int i = 0; i < n; ++i) {
            printf("Введіть рядок %d: ", i + 1);
            if (scanf("%99s", buffer) != 1 || getchar() != '\n') {
                clearInputBuffer();
                printf("Помилка при введені: ");
                i--;
                continue;
            }
            int length = strlen(buffer);
            strings[i] = malloc(length * sizeof(char));
            strcpy(strings[i], buffer);
        } //зчитування рядків

        sort(strings, n);

        printf("\nВідсотрований масив рядків:\n\n");
        for (int i = 0; i < n; ++i) {
            printf("%s\n", strings[i]);
            free(strings[i]);
        } // вивід відсортованих рядків


        printf("\nБажаєте перезапустити програму? (y/n): ");
    } while (getchar() == 'y' || getchar() == 'Y');

    return 0;
}

void sort(char **mass, int num) {
    for (int i = 0; i < num - 1; i++) {
        for (int j = i + 1; j < num; j++) {
            if (strcmp(mass[i], mass[j]) > 0) {
                char *tmp;
                tmp = mass[i];
                mass[i] = mass[j];
                mass[j] = tmp;
            }
        }
    }
}

void clearInputBuffer() {
    while ((getchar()) != '\n');
}

int getNumberOfStrings() {
    int n;
    printf("Введіть к-ть рядків: ");
    while (scanf("%d", &n) != 1 || n <= 0 || n > 100 || getchar() != '\n') {
        clearInputBuffer();
        printf("Помилка при введені: введіть ще раз ");

    }
    printf("\n");
    return n;
}













