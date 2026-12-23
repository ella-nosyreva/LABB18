#define _CRT_SECURE_NO_WARNINGS
#include "database.h"
#include <stdio.h>

#ifdef _WIN32
#include <windows.h>
#include <locale.h>
#endif

int main(void)
{
#ifdef _WIN32
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_CTYPE, "RUS");
#endif

    Computer computers[MAX_COMPUTERS];
    int n = 0;
    int mode = 0;

    printf("Программа учёта компьютеров и поиска записей с ОЗУ более %d Гбайт\n\n", RAM_LIMIT_GB);

    while (1) {
        printf("Выберите способ заполнения данных:\n");
        printf("1 - ввод с клавиатуры\n");
        printf("2 - использовать тестовые данные\n");
        printf("3 - загрузить данные из файла (%s)\n", DATA_FILENAME);
        printf("Ваш выбор: ");

        if (scanf("%d", &mode) == 1 && (mode == MODE_MANUAL || mode == MODE_TEST || mode == MODE_FILE)) {
            clear_input_buffer();
            break;
        }
        printf("Ошибка выбора режима. Введите 1, 2 или 3.\n\n");
        clear_input_buffer();
    }

    if (mode == MODE_MANUAL) {
        while (1) {
            printf("\nВведите количество компьютеров (от %d до %d): ", MIN_COMPUTERS, MAX_COMPUTERS);
            if (scanf("%d", &n) == 1 && n >= MIN_COMPUTERS && n <= MAX_COMPUTERS) {
                clear_input_buffer();
                break;
            }
            printf("Ошибка: количество должно быть от %d до %d.\n", MIN_COMPUTERS, MAX_COMPUTERS);
            clear_input_buffer();
        }

        for (int i = 0; i < n; i++) {
            input_computer(&computers[i], i);
        }

        if (save_computers_to_file(DATA_FILENAME, computers, n) == 0) {
            printf("\nВведённые данные сохранены в файл %s\n\n", DATA_FILENAME);
        }
    }
    else if (mode == MODE_TEST) {
        n = fill_test_computers(computers);
        printf("\nЗагружены тестовые данные (%d компьютеров):\n\n", n);
        print_all_computers(computers, n);
        save_computers_to_file(DATA_FILENAME, computers, n);
    }
    else {
        n = load_computers_from_file(DATA_FILENAME, computers, MAX_COMPUTERS);
        if (n <= 0) {
            printf("\nНе удалось загрузить данные из файла %s (файл не найден или пуст).\n", DATA_FILENAME);
            return 1;
        }
        printf("\nЗагружены данные из файла %s (%d компьютеров):\n\n", DATA_FILENAME, n);
        print_all_computers(computers, n);
    }

    print_ram_gt_limit(computers, n, RAM_LIMIT_GB);

    return 0;
}