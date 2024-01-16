// TASK 2

#include <stdio.h>

int main() {
    int day = 0, month = 0, year = 0, n = 0;
    char restart;
    char date[11];
    int result;

    do {
        printf("Введіть дату у форматі DD.MM.YYYY: ");
        result = scanf("%10s", date);
        if (result != 1) {
            printf("Помилка при введені. Бажаєте продовжити (y/n)? ");
            while (getchar() != '\n');
            restart = getchar();
            while (getchar() != '\n');
            continue;
        }

        result = sscanf(date, "%d.%d.%d", &day, &month, &year);

        if (result != 3 || day < 1 || month < 1 || month > 12 || year < 1) {
            printf("Некоректний формат дати. Бажаєте спробувати ще раз (y/n)? ");
            while (getchar() != '\n');
            restart = getchar();
            while (getchar() != '\n');
            continue;
        }

        if ((month == 4 || month == 6 || month == 9 || month == 11) && day > 30) {
            printf("Помилка: невірна дата для цього місяця.\n");
            printf("Бажаєте спробувати ще раз (y/n)? ");
            while (getchar() != '\n');
            restart = getchar();
            while (getchar() != '\n');
            continue;
        } else if (month == 2) {
            if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
                if (day > 29) {
                    printf("Помилка: невірна дата для цього місяця та року.\n");
                    printf("Бажаєте спробувати ще раз (y/n)? ");
                    while (getchar() != '\n');
                    restart = getchar();
                    while (getchar() != '\n');
                    continue;
                }
            } else {
                if (day > 28) {
                    printf("Помилка: невірна дата для цього місяця та року.\n");
                    printf("Бажаєте спробувати ще раз (y/n)? ");
                    while (getchar() != '\n');
                    restart = getchar();
                    while (getchar() != '\n');
                    continue;
                }
            }
        }

        if (month > 2) {
            n = 0;
        }

        if (month <= 2 && (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0)) {
            n = 1;
        }

        int intmonth = 0;
        int intyear = 0;
        intmonth = 30.56 * month;
        intmonth = (int)intmonth;
        intyear = 365.25 * year;
        intyear = (int)intyear;
        int d = 0;
        d = (intyear + intmonth + day + n) % 7;

        char *days[] = { "Понеділок", "Вівторок", "Середа", "Четвер", "П'ятниця", "Субота", "Неділя"};

        printf("Дата: %02d.%02d.%04d - %s\n", day, month, year, days[d]);

        printf("Бажаєте продовжити (y/n)? ");
        while (getchar() != '\n');
        restart = getchar();
        while (getchar() != '\n');
    } while (restart == 'y' || restart == 'Y');
    return 0;
}

