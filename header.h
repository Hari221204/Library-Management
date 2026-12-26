#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define FINE 5
#define DAYS 7

typedef struct book
{
    char book_id[20];
    char book_name[50];
    char author[50];
    char topic[30];
    int available;
    time_t entry_date;
    struct book *next;
} BOOK;

typedef struct student
{
    int student_id;
    char student_name[50];
    char book_id[20];
    char book_name[50];
    time_t receive_date;
    time_t due_date;
    time_t return_date;
    int fine;
    struct student *next;
} ST;

/* Defined once in main.c; shared by all source files. */
extern BOOK *bptr;
extern ST *sptr;
extern int book_count[5];

void add_end(void);
void display_books(void);
void take_book(void);
void return_book(void);
void display_records(void);
void delete_book(void);
void modify_book(void);
void save_data(void);
void load_data(void);
void print_date(time_t t);
int generate_book_id(BOOK *temp, int choice);
BOOK *find_book(const char *id);
int calculate_fine(time_t due, time_t returned);
void free_data(void);

#endif
