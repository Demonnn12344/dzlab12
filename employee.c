#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

struct Date {
    int day;
    int month;
    int year;
};

struct Employee {
    char surname[100];
    char name[100];
    char patronymic[100];
    char position[100];
    double salary;
    struct Date birth_date;
};

int read_employee(struct Employee *employee, int number) {
    printf("\nСотрудник %d\n", number);
    printf("Введите фамилию: ");
    if (scanf(" %99[^\n]", employee->surname) != 1) {
        return 0;
    }
    printf("Введите имя: ");
    if (scanf(" %99[^\n]", employee->name) != 1) {
        return 0;
    }
    printf("Введите отчество: ");
    if (scanf(" %99[^\n]", employee->patronymic) != 1) {
        return 0;
    }
    printf("Введите должность: ");
    if (scanf(" %99[^\n]", employee->position) != 1) {
        return 0;
    }
    printf("Введите зарплату: ");
    if (scanf("%lf", &employee->salary) != 1 || employee->salary < 0) {
        printf("Некорректная зарплата.\n");
        return 0;
    }
    printf("Введите дату рождения (ДД.ММ.ГГГГ): ");
    if (scanf("%d.%d.%d", &employee->birth_date.day,
        &employee->birth_date.month, &employee->birth_date.year) != 3 ||
        employee->birth_date.day < 1 || employee->birth_date.day > 31 ||
        employee->birth_date.month < 1 || employee->birth_date.month > 12 ||
        employee->birth_date.year < 1) {
        printf("Некорректная дата рождения.\n");
        return 0;
    }

    return 1;
}

int writefile(const char *filename, const struct Employee employees[], int count) {
    FILE *out;
    const struct Employee *employee;
    int i;
    int success = 1;

    out = fopen(filename, "w");
    if (out == NULL) {
        return 0;
    }

    for (i = 0; i < count; i++) {
        employee = &employees[i];
        if (fprintf(out, "%s\t%s\t%s\t%s\t%.2f\t%02d.%02d.%04d\n",
            employee->surname, employee->name, employee->patronymic,
            employee->position, employee->salary, employee->birth_date.day,
            employee->birth_date.month, employee->birth_date.year) < 0) {
            success = 0;
            break;
        }
    }

    return fclose(out) != EOF && success;
}

int main() {
    struct Employee employees[100];
    int count;
    int i;

    setlocale(LC_CTYPE, "");

    printf("Введите количество сотрудников (от 1 до 100): ");
    if (scanf("%d", &count) != 1 || count < 1 || count > 100) {
        printf("Некорректное количество сотрудников.\n");
        return 1;
    }

    for (i = 0; i < count; i++) {
        if (!read_employee(&employees[i], i + 1)) {
            return 1;
        }
    }

    if (!writefile("employees.txt", employees, count)) {
        printf("Не удалось записать employees.txt.\n");
        return 1;
    }

    printf("Данные записаны в employees.txt.\n");
    return 0;
}
