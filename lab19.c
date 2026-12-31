#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_EMPLOYEES 20

typedef struct {
    char surname[50];
    char name[50];
    char patronymic[50];
    char position[60];
    char gender[10];
    int day;
    int month;
    int year;
    int years;
} Employee;

void prepare_number_file(char *name);
double function_value(double x);
void write_table(char *name, double xmin, double xmax, double step, int mode);
int is_valid_date(int day, int month, int year);
int experience_years(int day, int month, int year);
void write_employees(char *name, Employee *employees, int n);

int main(void)
{
    static Employee employees[MAX_EMPLOYEES];
    int n, i, mode;
    double xmin, xmax, step;

    setlocale(LC_CTYPE, ".UTF8");

    printf("=== Задание 1: number.txt ===\n");
    prepare_number_file("number.txt");
    printf("Файл number.txt создан/дополнен\n");

    printf("\n=== Задание 2: temp.txt ===\n");
    printf("Введите xmin, xmax и шаг табуляции: ");
    if (scanf("%lf %lf %lf", &xmin, &xmax, &step) != 3 ||
        xmin > xmax || step <= 0)
    {
        printf("Ошибка: нужно xmin <= xmax и step > 0\n");
        return 1;
    }
    printf("1 — записать в новый файл, 2 — дописать в существующий: ");
    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2))
    {
        printf("Ошибка: выберите 1 или 2\n");
        return 1;
    }
    write_table("temp.txt", xmin, xmax, step, mode);
    printf("Файл temp.txt записан\n");

    printf("\n=== Задание 3: employees.txt ===\n");
    printf("Введите количество сотрудников (1..%d): ", MAX_EMPLOYEES);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_EMPLOYEES)
    {
        printf("Ошибка: неверное количество\n");
        return 1;
    }

    for (i = 0; i < n; i++)
    {
        printf("\nСотрудник %d\n", i + 1);
        printf("Фамилия: ");
        if (scanf("%49s", employees[i].surname) != 1)
            return 1;
        printf("Имя: ");
        if (scanf("%49s", employees[i].name) != 1)
            return 1;
        printf("Отчество: ");
        if (scanf("%49s", employees[i].patronymic) != 1)
            return 1;
        printf("Должность: ");
        if (scanf("%59s", employees[i].position) != 1)
            return 1;
        printf("Пол: ");
        if (scanf("%9s", employees[i].gender) != 1)
            return 1;

        do
        {
            printf("Дата приёма (день месяц год): ");
            if (scanf("%d %d %d", &employees[i].day,
                      &employees[i].month, &employees[i].year) != 3)
                return 1;
            if (!is_valid_date(employees[i].day, employees[i].month, employees[i].year))
                printf("Неверная дата. Повторите ввод.\n");
        } while (!is_valid_date(employees[i].day, employees[i].month, employees[i].year));

        employees[i].years = experience_years(employees[i].day,
                                              employees[i].month,
                                              employees[i].year);
    }

    write_employees("employees.txt", employees, n);
    printf("Файл employees.txt записан\n");

    return 0;
}

void prepare_number_file(char *name)
{
    FILE *check, *out;

    check = fopen(name, "r");
    if (check == NULL)
    {
        out = fopen(name, "w");
        if (out != NULL)
        {
            fprintf(out, "5\n");
            fclose(out);
        }
    }
    else
    {
        fclose(check);
    }

    out = fopen(name, "a");
    if (out != NULL)
    {
        fprintf(out, "12.56\n");
        fclose(out);
    }
}

double function_value(double x)
{
    return fabs(exp(x) - 2) - x * x;
}

void write_table(char *name, double xmin, double xmax, double step, int mode)
{
    FILE *out;
    double x;
    int i, steps;

    steps = (int)((xmax - xmin) / step + 0.5) + 1;
    out = fopen(name, (mode == 1) ? "w" : "a");
    if (out == NULL)
    {
        printf("Ошибка открытия файла %s\n", name);
        return;
    }

    if (mode == 1)
        fprintf(out, "x\tf(x)\n");

    for (i = 0; i < steps; i++)
    {
        x = xmin + i * step;
        fprintf(out, "%.4f\t%.6f\n", x, function_value(x));
    }

    fclose(out);
}

int is_valid_date(int day, int month, int year)
{
    int days_in_month[] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    time_t t = time(NULL);
    struct tm *now = localtime(&t);
    int current_year, current_month, current_day;

    if (now == NULL || year < 1900 || month < 1 || month > 12 || day < 1)
        return 0;

    current_year = now->tm_year + 1900;
    current_month = now->tm_mon + 1;
    current_day = now->tm_mday;

    if (year > current_year ||
        (year == current_year && (month > current_month ||
         (month == current_month && day > current_day))))
        return 0;

    if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
        days_in_month[1] = 29;

    return day <= days_in_month[month - 1];
}

int experience_years(int day, int month, int year)
{
    time_t t = time(NULL);
    struct tm *now = localtime(&t);
    int current_year, current_month, current_day, years;

    if (now == NULL)
        return 0;

    current_year = now->tm_year + 1900;
    current_month = now->tm_mon + 1;
    current_day = now->tm_mday;

    years = current_year - year;
    if (current_month < month ||
        (current_month == month && current_day < day))
        years--;

    return (years < 0) ? 0 : years;
}

void write_employees(char *name, Employee *employees, int n)
{
    FILE *out;
    int i;

    out = fopen(name, "w");
    if (out == NULL)
    {
        printf("Ошибка открытия файла %s\n", name);
        return;
    }

    for (i = 0; i < n; i++)
    {
        fprintf(out, "%s %s %s %s %s %02d.%02d.%04d %d\n",
                employees[i].surname,
                employees[i].name,
                employees[i].patronymic,
                employees[i].position,
                employees[i].gender,
                employees[i].day,
                employees[i].month,
                employees[i].year,
                employees[i].years);
    }

    fclose(out);
}
