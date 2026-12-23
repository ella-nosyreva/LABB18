#define _CRT_SECURE_NO_WARNINGS
#include "database.h"
#include <stdio.h>
#include <string.h>

void clear_input_buffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

void input_computer(Computer* c, int index)
{
    printf("\nКомпьютер %d:\n", index + 1);

    do {
        printf("  Название (без пробелов): ");
        if (scanf("%63s", c->name) != 1 || strlen(c->name) == 0) {
            printf("  Ошибка ввода названия. Повторите.\n");
            clear_input_buffer();
            c->name[0] = '\0';
        }
    } while (c->name[0] == '\0');
    clear_input_buffer();

    while (1) {
        printf("  Частота процессора (ГГц): ");
        if (scanf("%lf", &c->frequency) == 1 && c->frequency > 0.0) {
            break;
        }
        printf("  Ошибка: введите положительное число.\n");
        clear_input_buffer();
    }
    clear_input_buffer();

    while (1) {
        printf("  Объём оперативной памяти (Гбайт): ");
        if (scanf("%d", &c->ram) == 1 && c->ram > 0) {
            break;
        }
        printf("  Ошибка: введите целое положительное число.\n");
        clear_input_buffer();
    }
    clear_input_buffer();

    while (1) {
        printf("  Наличие DVD-ROM (1 - да, 0 - нет): ");
        if (scanf("%d", &c->has_dvd) == 1 && (c->has_dvd == 0 || c->has_dvd == 1)) {
            break;
        }
        printf("  Ошибка: введите 1 или 0.\n");
        clear_input_buffer();
    }
    clear_input_buffer();

    while (1) {
        printf("  Стоимость (руб.): ");
        if (scanf("%lf", &c->price) == 1 && c->price >= 0.0) {
            break;
        }
        printf("  Ошибка: введите неотрицательное число.\n");
        clear_input_buffer();
    }
    clear_input_buffer();
}

int fill_test_computers(Computer* arr)
{
    Computer samples[TEST_COMPUTERS_COUNT] = {
        { "Dell_OptiPlex",  3.40, 16, 1,  55000.00 },
        { "HP_Pavilion",    2.80,  8, 0,  42000.00 },
        { "Lenovo_Legion",  4.20, 32, 0, 115000.00 },
        { "Acer_Aspire",    2.50,  4, 1,  28000.00 },
        { "ASUS_ProArt",    3.80, 10, 0,  89000.00 },
        { "MSI_Creator",    4.50, 64, 1, 175000.00 }
    };

    for (int i = 0; i < TEST_COMPUTERS_COUNT; i++) {
        arr[i] = samples[i];
    }

    return TEST_COMPUTERS_COUNT;
}

void print_computer(const Computer* c)
{
    if (c == NULL) {
        return;
    }

    printf("Компьютер: %s\n", c->name);
    printf("  Частота: %.2f ГГц\n", c->frequency);
    printf("  Оперативная память: %d Гбайт\n", c->ram);
    printf("  DVD-ROM: %s\n", c->has_dvd ? "Есть" : "Нет");
    printf("  Стоимость: %.2f руб.\n\n", c->price);
}

void print_all_computers(const Computer* arr, int count)
{
    for (int i = 0; i < count; i++) {
        print_computer(&arr[i]);
    }
}

void print_ram_gt_limit(const Computer* arr, int count, int limit_gb)
{
    int found = 0;

    printf("Компьютеры с объёмом оперативной памяти больше %d Гбайт:\n\n", limit_gb);
    for (int i = 0; i < count; i++) {
        if (arr[i].ram > limit_gb) {
            print_computer(&arr[i]);
            found++;
        }
    }

    if (found == 0) {
        printf("Подходящих компьютеров не найдено.\n");
    }
    else {
        printf("Количество подходящих компьютеров: %d\n", found);
    }
}

int save_computers_to_file(const char* filename, const Computer* arr, int count)
{
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        return -1;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %.2f %d %d %.2f\n",
            arr[i].name,
            arr[i].frequency,
            arr[i].ram,
            arr[i].has_dvd,
            arr[i].price);
    }

    if (fclose(file) == EOF) {
        return -1;
    }

    return 0;
}

int load_computers_from_file(const char* filename, Computer* arr, int max_count)
{
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    int count = 0;
    while (count < max_count &&
        fscanf(file, "%63s %lf %d %d %lf",
            arr[count].name,
            &arr[count].frequency,
            &arr[count].ram,
            &arr[count].has_dvd,
            &arr[count].price) == 5) {
        count++;
    }

    fclose(file);
    return count;
}