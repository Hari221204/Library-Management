#include "header.h"

/* Save data, not the linked list addresses. */
void save_data(void)
{
    FILE *fp;
    BOOK *b = bptr, book;
    ST *s = sptr, student;
    int ok;

    fp = fopen("books.dat", "wb");
    if (fp == NULL)
    {
        perror("books.dat");
        return;
    }

    ok = fwrite(book_count, sizeof(int), 5, fp) == 5;
    while (b != NULL && ok)
    {
        book = *b;
        book.next = NULL;
        ok = fwrite(&book, sizeof(BOOK), 1, fp) == 1;
        b = b->next;
    }

    if (fclose(fp) != 0)
        ok = 0;
    if (!ok)
    {
        printf("Unable to save books!\n");
        return;
    }

    fp = fopen("students.dat", "wb");
    if (fp == NULL)
    {
        perror("students.dat");
        return;
    }

    while (s != NULL && ok)
    {
        student = *s;
        student.next = NULL;
        ok = fwrite(&student, sizeof(ST), 1, fp) == 1;
        s = s->next;
    }

    if (fclose(fp) != 0)
        ok = 0;

    printf(ok ? "Data saved successfully!\n" : "Unable to save student records!\n");
}
