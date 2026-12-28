#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>

int main(void) {
    FILE *out;
    int choice;
    int written;

    printf("1. Создать number.txt и записать цифру 5\n");
    printf("2. Дописать число 12,56\n");
    printf("Выберите действие: ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 2) {
        printf("Неверный номер действия.\n");
        return 1;
    }

    out = fopen("number.txt", choice == 1 ? "w" : "a");
    if (out == NULL) {
        printf("Ошибка открытия number.txt.\n");
        return 1;
    }

    if (choice == 1) {
        written = fprintf(out, "%d\n", 5);
    } else {
        written = fprintf(out, "12,56\n");
    }

    if (fclose(out) == EOF || written < 0) {
        printf("Ошибка записи в number.txt.\n");
        return 1;
    }

    printf("Данные записаны в number.txt.\n");
    return 0;
}
