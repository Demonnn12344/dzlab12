#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

struct Date
{
    int d, m, y;
};

struct Employee
{
    char fam[100];
    char name[100];
    char otch[100];
    char post[200];
    double salary;
    struct Date birth;
};

int writefile(const char *fname, const struct Employee s[], int n);

int main(void)
{
    setlocale(LC_ALL, "");
    struct Employee s[100];
    int n;

    printf("Введите количество сотрудников (1-100): ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 100)
    {
        puts("Ошибка: введите число от 1 до 100.");
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        printf("\nСотрудник %d\n", i + 1);
        printf("Введите фамилию, имя и отчество: ");
        if (scanf("%99s %99s %99s", s[i].fam, s[i].name, s[i].otch) != 3)
            return 1;

        printf("Введите должность: ");
        if (scanf(" %199[^\n]", s[i].post) != 1)
            return 1;

        for (int j = 0; s[i].post[j] != '\0'; j++)
        {
            if (s[i].post[j] == ' ' || s[i].post[j] == '\t')
                s[i].post[j] = '_';
        }

        printf("Введите зарплату: ");
        if (scanf("%lf", &s[i].salary) != 1 || s[i].salary < 0)
            return 1;

        printf("Введите дату рождения (ДД.ММ.ГГГГ): ");
        if (scanf("%d.%d.%d", &s[i].birth.d, &s[i].birth.m, &s[i].birth.y) != 3)
            return 1;
    }

    if (!writefile("employees.txt", s, n))
    {
        puts("Ошибка записи в файл.");
        return 1;
    }

    puts("Данные записаны в employees.txt");
    return 0;
}

int writefile(const char *fname, const struct Employee s[], int n)
{
    FILE *f = fopen(fname, "w");
    if (f == NULL)
        return 0;

    for (int i = 0; i < n; i++)
    {
        if (fprintf(f, "%s %s %s %s %.2f %02d.%02d.%04d\n",
                    s[i].fam, s[i].name, s[i].otch, s[i].post,
                    s[i].salary, s[i].birth.d, s[i].birth.m, s[i].birth.y) < 0)
        {
            fclose(f);
            return 0;
        }
    }

    return fclose(f) == 0;
}
