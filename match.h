#ifndef MATCH_H
#define MATCH_H

typedef struct {
    char sport[100];
    char teams[100];
    char score[50];
} Match;

Match* load_db(const char *filename, int *count);
void save_db(const char *filename, Match *arr, int count);

void print_all(Match *arr, int count);
void search_match(Match *arr, int count);
Match* add_match(Match *arr, int *count);
Match* delete_match(Match *arr, int *count);
void edit_match(Match *arr, int count);

#endif
