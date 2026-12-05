#include "match.h"
#include <stdio.h>
#include <stdlib.h>

#define FILE_NAME "matches.bin"

int main(void) {
    int count = 0;
    Match *db = load_db(FILE_NAME, &count);
    char buf[16];

    while (1) {
        printf("\n1. Показать матчи\n");
        printf("2. Поиск\n");
        printf("3. Добавить матч\n");
        printf("4. Удалить матч\n");
        printf("5. Редактировать матч\n");
        printf("0. Выход\n");
        printf("Выберите пункт: ");

        fgets(buf, sizeof(buf), stdin);
        int choice = atoi(buf);

        if (choice == 0) break;

        switch (choice) {
            case 1: print_all(db, count); break;
            case 2: search_match(db, count); break;
            case 3: db = add_match(db, &count); save_db(FILE_NAME, db, count); break;
            case 4: db = delete_match(db, &count); save_db(FILE_NAME, db, count); break;
            case 5: edit_match(db, count); save_db(FILE_NAME, db, count); break;
            default: printf("Нет такого пункта.\n");
        }
    }

    save_db(FILE_NAME, db, count);
    free(db);
    return 0;
}
