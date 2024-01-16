#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CREATE_FILE 1
#define FILE_WORK 1
#define CREATE_RECORD 1
#define RECORDS_WORK 2
#define READ_FILE 2
#define READ_RECORD 2
#define REMOVE_FILE 3
#define EDIT_RECORD 3
#define EXIT 3
#define SORT_RECORD 4
#define TO_RECORDS 4
#define INSERT_RECORD 5
#define REMOVE_RECORD 6
#define TO_MENU 7
#define MAX_VALUE 1e9
#define MIN_VALUE 0
#define BUFFER_SIZE 100
#define FILE_NAME "file.txt"

struct Region {
    char name[BUFFER_SIZE];
    float area;
    int population;
} Region;

void clearInputBuffer();

int validateInputInt(int minValue, int maxValue);

float validateInputFloat(float minValue, float maxValue);

void validateInputString(char buffer[]);

int compareRegions(const void *a, const void *b);

void loadFile(struct Region **regions, int *records_count);

void saveFile(struct Region *regions, int records_count);

void readRecord(struct Region *regions, int records_count);

void createRecord(struct Region **regions, int *records_count);

void editRecord(struct Region *regions, int records_count);

void sortRecords(struct Region *regions, int records_count);

void insertRecord(struct Region **regions, int *records_count);

void deleteRecord(struct Region **regions, int *records_count);

void createFile(struct Region **regions, int *records_count);

void readFile();

void removeFile(struct Region **regions, int *records_count);

void choiceAction(int *choice_action);

void choiceNextActionFile(int *choice_next_action_file);

void choiceNextActionRecord(int *choice_next_action_record);

int main() {
    struct Region *regions = NULL;
    int records_count = 0;

    loadFile(&regions, &records_count);
    int choice_action;
    do {
        int choice_next_action_file;
        int choice_next_action_record;
        choiceAction(&choice_action);

        switch (choice_action) {
            case FILE_WORK:
                do {
                    choiceNextActionFile(&choice_next_action_file);
                    switch (choice_next_action_file) {
                        case CREATE_FILE:
                            createFile(&regions, &records_count);
                            break;
                        case READ_FILE:
                            readFile();
                            break;
                        case REMOVE_FILE:
                            removeFile(&regions, &records_count);
                            break;
                        case TO_RECORDS:
                            break;
                        default:
                            printf("Невірний вибір!");
                            break;
                    }
                } while (choice_next_action_file != TO_RECORDS);
            case RECORDS_WORK:
                do {
                    choiceNextActionRecord(&choice_next_action_record);
                    switch (choice_next_action_record) {
                        case CREATE_RECORD:
                            createRecord(&regions, &records_count);
                            break;
                        case READ_RECORD:
                            readRecord(regions, records_count);
                            break;
                        case EDIT_RECORD:
                            editRecord(regions, records_count);
                            saveFile(regions, records_count);
                            break;
                        case SORT_RECORD:
                            sortRecords(regions, records_count);
                            saveFile(regions, records_count);
                            break;
                        case INSERT_RECORD:
                            insertRecord(&regions, &records_count);
                            saveFile(regions, records_count);
                            break;
                        case REMOVE_RECORD:
                            deleteRecord(&regions, &records_count);
                            saveFile(regions, records_count);
                            break;
                        case TO_MENU:
                            break;
                        default:
                            printf("Невірний вибір!");
                            break;
                    }
                } while (choice_next_action_record != TO_MENU);
                break;
            case EXIT:
                break;
            default:
                printf("Невірний вибір!");
                break;
        }
    } while (choice_action != EXIT);
    if (regions != NULL) {
        free(regions);
    }
    return 0;
}

void clearInputBuffer() {
    while ((getchar()) != '\n');
}

int validateInputInt(int minValue, int maxValue) {
    int value;
    while (scanf("%d", &value) != 1 || value < minValue || value > maxValue || getchar() != '\n') {
        clearInputBuffer();
        printf("Помилка при введені: введіть ще раз ");
    }
    return value;
}

float validateInputFloat(float minValue, float maxValue) {
    float value;
    while (scanf("%f", &value) != 1 || value < minValue || value > maxValue || getchar() != '\n') {
        clearInputBuffer();
        printf("Помилка при введені: введіть ще раз ");
    }
    return value;
}

void validateInputString(char buffer[]) {
    while (scanf("%99s", buffer) != 1 || getchar() != '\n') {
        clearInputBuffer();
        printf("Помилка при введені: ");

    }
}

int compareRegions(const void *a, const void *b) {
    return strcmp(((struct Region *) a)->name, ((struct Region *) b)->name);
}

void loadFile(struct Region **regions, int *records_count) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        *records_count = 0;
        return;
    }

    fscanf(file, "%d\n", records_count);

    if (*records_count > 0) {
        *regions = (struct Region *) malloc(*records_count * sizeof(struct Region));
        for (int i = 0; i < *records_count; ++i) {
            fscanf(file, "%s %f %d\n", (*regions)[i].name, &(*regions)[i].area, &(*regions)[i].population);
        }


    }

    fclose(file);
}

void saveFile(struct Region *regions, int records_count) {
    FILE *file = fopen(FILE_NAME, "w");
    fprintf(file, "%d\n", records_count);
    for (int i = 0; i < records_count; ++i) {

        fprintf(file, "%-20s \t\t\t   %-10.2f  \t\t\t    %-15d\n", regions[i].name, regions[i].area,
                regions[i].population);
    }
    fclose(file);
}

void readRecord(struct Region *regions, int records_count) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        perror("Помилка");
        return;
    }
    fclose(file);

    char regionName[BUFFER_SIZE];
    printf("Введіть назву області для відображення: ");
    validateInputString(regionName);
    int found = 0;
    for (int i = 0; i < records_count; ++i) {
        if (strcmp(regions[i].name, regionName) == 0) {
            found = 1;
            printf("Назва області: %s | Площа: %.1f | Кількість населення: %d\n", regions[i].name, regions[i].area,
                   regions[i].population);
            break;
        }
    }

    if (!found) {
        printf("Запис %s не знайдено.\n", regionName);
    }
}

void createRecord(struct Region **regions, int *records_count) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        perror("Помилка");
        return;
    }
    fclose(file);

    (*records_count)++;
    *regions = (struct Region *) realloc(*regions, *records_count * sizeof(struct Region));

    printf("Введіть назву області: ");
    validateInputString((*regions)[*records_count - 1].name);
    printf("Введіть площу: ");
    (*regions)[*records_count - 1].area = validateInputFloat(MIN_VALUE, MAX_VALUE);
    printf("Введіть кількість населення: ");
    (*regions)[*records_count - 1].population = validateInputInt(MIN_VALUE, MAX_VALUE);
    printf("Запис створений успішно!\n");

    file = fopen(FILE_NAME, "a");
//    fprintf(file, "%s %f %d\n", (*regions)[*records_count - 1].name, (*regions)[*records_count-1].area, (*regions)[*records_count-1].population);

    fprintf(file, "%-20s \t\t\t   %-10.2f  \t\t\t    %-15d\n",
            (*regions)[*records_count - 1].name, (*regions)[*records_count - 1].area,
            (*regions)[*records_count - 1].population);
//    }
    fclose(file);
    file = fopen(FILE_NAME, "r+b");

    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    int currentCount;
    int newCount = *records_count;
    fseek(file, 0, SEEK_SET);
    fscanf(file, "%d", &currentCount);

    fseek(file, 0, SEEK_SET);
    fprintf(file, "%d", newCount);

    fclose(file);

}

void editRecord(struct Region *regions, int records_count) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        perror("Помилка");
        return;
    }
    fclose(file);

    char regionName[BUFFER_SIZE];
    printf("Введіть назву області для редагування: ");
    validateInputString(regionName);
    int found = 0;
    for (int i = 0; i < records_count; ++i) {
        if (strcmp(regions[i].name, regionName) == 0) {
            found = 1;
            printf("Введіть нову площу для %s: ", regions[i].name);
            regions[i].area = validateInputFloat(MIN_VALUE, MAX_VALUE);
            printf("Введіть кількість населення для %s: ", regions[i].name);
            regions[i].population = validateInputInt(MIN_VALUE, MAX_VALUE);
            printf("Запис області %s змінено успішно!\n", regionName);
            break;
        }
    }

    if (!found) {
        printf("Запис %s не знайдено!\n", regionName);
    }
}

void sortRecords(struct Region *regions, int records_count) {
    qsort(regions, records_count, sizeof(struct Region), compareRegions);
    printf("Записи успішно впорядковано!\n");
}

void insertRecord(struct Region **regions, int *records_count) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        perror("Помилка");
        return;
    }
    fclose(file);

    int position;
    printf("Введіть позицію запису, після якого ви хочете додати новий запис(0 - %d): ", *records_count);
    position = validateInputInt(0, *records_count);
    if (position >= 0 && position <= *records_count) {
        (*records_count)++;
        *regions = (struct Region *) realloc(*regions, *records_count * sizeof(struct Region));

        for (int i = *records_count - 1; i > position; --i) {
            (*regions)[i] = (*regions)[i - 1];
        }

        printf("Введіть дані для нового запису:\n");
        printf("Введіть назву області: ");
        validateInputString((*regions)[position].name);
        printf("Введіть площу: ");
        (*regions)[position].area = validateInputFloat(MIN_VALUE, MAX_VALUE);
        printf("Введіть к-ть населення: ");
        (*regions)[position].population = validateInputInt(MIN_VALUE, MAX_VALUE);
        printf("Новий запис успішно додано!\n");
    } else {
        printf("Невірна позиція!\n");
    }


}

void deleteRecord(struct Region **regions, int *records_count) {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        perror("Помилка");
        return;
    }
    fclose(file);

    char regionName[BUFFER_SIZE];
    printf("Введіть назву області для видалення: ");
    validateInputString(regionName);
    int found = 0;
    for (int i = 0; i < *records_count; ++i) {
        if (strcmp((*regions)[i].name, regionName) == 0) {
            found = 1;
            for (int j = i; j < *records_count - 1; ++j) {
                (*regions)[j] = (*regions)[j + 1];
            }
            (*records_count)--;
            *regions = (struct Region *) realloc(*regions, *records_count * sizeof(struct Region));
            printf("Запис %s видалено успішно!\n", regionName);
            break;
        }
    }

    if (!found) {
        printf("Запис %s не знайдено!\n", regionName);
    }
}

void createFile(struct Region **regions, int *records_count) {
    *regions = NULL;
    *records_count = 0;
    FILE *file = fopen(FILE_NAME, "w");
    if (file != NULL) {
        fprintf(file, "%d\n", *records_count);
        printf("Файл створився успішно!\n");

    } else {
        printf("Файл створився не успішно!\n");
    }
    fclose(file);
}

void readFile() {
    char line[sizeof(struct Region)];
    printf("%-20s%-10s%-15s\n", "Назва області  ", "   \t\t\t       Площа    \t\t\t    ", "Кількість населення");
    FILE *file = fopen(FILE_NAME, "r+");
    if (file == NULL) {
        perror("Помилка");
        return;
    }
    fseek(file, 2, SEEK_CUR);
    while (fgets(line, 100, file) != NULL) {
        printf("%s", line);
    }
    fclose(file);
}

void removeFile(struct Region **regions, int *records_count) {
    if (remove(FILE_NAME) == 0) {
        *regions = NULL;
        *records_count = 0;
        free(*regions);
        printf("Файл видалено успішно!\n");
    } else {
        printf("Файлу не існує!\n");
    }
}

void choiceAction(int *choice_action) {
    printf("Ця програма працює з файлами, всі доступні дії будуть наведені нижче.\n");
    printf("Ви в меню, виберіть дію:\n");
    printf("1. Робота з файлом\n");
    printf("2. Робота з записами\n");
    printf("3. Закінчити роботу \n");
    *choice_action = validateInputInt(1, 3);
}

void choiceNextActionFile(int *choice_next_action_file) {
    printf("1. Створити файл\n");
    printf("2. Зчитати файл\n");
    printf("3. Видалити файл\n");
    printf("4. Перейти до роботи з записами\n");
    *choice_next_action_file = validateInputInt(1, 4);
}

void choiceNextActionRecord(int *choice_next_action_record) {
    printf("1. Створити запис\n");
    printf("2. Зчитати запис\n");
    printf("3. Редагувати запис\n");
    printf("4. Впорядкувати записи\n");
    printf("5. Вставити запис\n");
    printf("6. Видалити запис\n");
    printf("7. Повернутися до меню\n");
    *choice_next_action_record = validateInputInt(1, 7);
}
