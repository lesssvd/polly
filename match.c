#include "match.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void input_str(const char *msg, char *buf, int size) {
    printf("%s", msg);
    fgets(buf, size, stdin);
    buf[strcspn(buf, "\n")] = '\0';
}

Match* load_db(const char *filename, int *count) {
    *count = 0;
    FILE *f = fopen(filename, "rb");
    if (!f) return NULL;

    Match *arr = NULL;
    Match temp;
    while (fread(&temp, sizeof(Match), 1, f) == 1) {
        arr = realloc(arr, (*count + 1) * sizeof(Match));
        arr[*count] = temp;
        (*count)++;
    }
    fclose(f);
    return arr;
}

void save_db(const char *filename, Match *arr, int count) {
    FILE *f = fopen(filename, "wb");
    if (!f) return;
    if (count > 0) {
        fwrite(arr, sizeof(Match), count, f);
    }
    fclose(f);
}

void print_all(Match *arr, int count) {
    if (count == 0) {
        printf("\nБаза пуста.\n");
        return;
    }
    printf("\n№  | Вид спорта      | Команды              | Счёт\n");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-2d | %-15s | %-20s | %s\n",
               i + 1, arr[i].sport, arr[i].teams, arr[i].score);
    }
}

void search_match(Match *arr, int count) {
    char buf[50];
    input_str("\nИскать по: 1 - виду спорта, 2 - команде: ", buf, sizeof(buf));
    int mode = atoi(buf);

    if (mode != 1 && mode != 2) {
        printf("Неверный выбор.\n");
        return;
    }

    input_str("Введите текст для поиска: ", buf, sizeof(buf));
    int found = 0;

    for (int i = 0; i < count; i++) {
        int ok = (mode == 1) ? (strstr(arr[i].sport, buf) != NULL)
                             : (strstr(arr[i].teams, buf) != NULL);
        if (ok) {
            printf("%d. %s | %s | %s\n", i + 1, arr[i].sport, arr[i].teams, arr[i].score);
            found++;
        }
    }
    if (!found) printf("Ничего не найдено.\n");
}

Match* add_match(Match *arr, int *count) {
    arr = realloc(arr, (*count + 1) * sizeof(Match));
    input_str("Вид спорта: ", arr[*count].sport, 50);
    input_str("Команды: ", arr[*count].teams, 50);
    input_str("Счёт: ", arr[*count].score, 20);
    (*count)++;
    printf("Матч добавлен!\n");
    return arr;
}

Match* delete_match(Match *arr, int *count) {
    if (*count == 0) {
        printf("База пуста.\n");
        return arr;
    }
    print_all(arr, *count);

    char buf[16];
    input_str("Номер для удаления: ", buf, sizeof(buf));
    int idx = atoi(buf) - 1;

    if (idx < 0 || idx >= *count) {
        printf("Неверный номер.\n");
        return arr;
    }

    for (int i = idx; i < *count - 1; i++) {
        arr[i] = arr[i + 1];
    }
    (*count)--;
    arr = realloc(arr, (*count) * sizeof(Match));
    printf("Удалено!\n");
    return arr;
}

void edit_match(Match *arr, int count) {
    if (count == 0) {
        printf("База пуста.\n");
        return;
    }
    print_all(arr, count);

    char buf[16];
    input_str("Номер для редактирования: ", buf, sizeof(buf));
    int idx = atoi(buf) - 1;

    if (idx < 0 || idx >= count) {
        printf("Неверный номер.\n");
        return;
    }

    input_str("Новый вид спорта: ", arr[idx].sport, 50);
    input_str("Новые команды: ", arr[idx].teams, 50);
    input_str("Новый счёт: ", arr[idx].score, 20);
    printf("Обновлено!\n");
}
