#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

double function(double x);

int main(void) {
    double start;
    double end;
    double step;
    double x;
    double next;
    double tolerance;
    int choice;
    int success = 1;
    FILE *out;

    printf("Введите начало, конец интервала и шаг через пробел: ");
    if (scanf("%lf%lf%lf", &start, &end, &step) != 3 ||
        !isfinite(start) || !isfinite(end) || !isfinite(step) ||
        start > end || step <= 0 || (start < end && start + step <= start)) {
        printf("Некорректный интервал или шаг.\n");
        return 1;
    }

    printf("1. Новая таблица\n");
    printf("2. Дописать таблицу\n");
    printf("Выберите действие: ");
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 2) {
        printf("Неверный номер действия.\n");
        return 1;
    }

    out = fopen("temp.txt", choice == 1 ? "w" : "a");
    if (out == NULL) {
        printf("Ошибка открытия temp.txt.\n");
        return 1;
    }

    tolerance = step * 1e-9;
    for (x = start; x <= end; x = next) {
        if (fprintf(out, "%.10g\t%.10g\n", x, function(x)) < 0) {
            success = 0;
            break;
        }

        next = x + step;
        if (x == end || next <= x || !isfinite(next)) {
            break;
        }
        if (next > end && next - end <= tolerance) {
            next = end;
        }
    }

    if (fclose(out) == EOF || !success) {
        printf("Ошибка записи в temp.txt.\n");
        return 1;
    }

    printf("Таблица записана в temp.txt.\n");
    return 0;
}

double function(double x) {
    return x * x; /* Пример. Здесь нужна формула из работы 8. */
}
