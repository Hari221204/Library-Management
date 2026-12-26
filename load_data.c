#include "header.h"

void load_data(void)
{
    FILE *fp;
    BOOK b, *bt, *bl = NULL;
    ST s, *st, *sl = NULL;

    fp = fopen("books.dat", "rb");
    if (fp != NULL)
    {
        if (fread(book_count, sizeof(int), 5, fp) != 5)
        {
            fclose(fp);
            fprintf(stderr, "Invalid books.dat. Loading stopped.\n");
            exit(EXIT_FAILURE);
        }

        while (fread(&b, sizeof(BOOK), 1, fp) == 1)
        {
            bt = malloc(sizeof(BOOK));
            if (bt == NULL)
                exit(EXIT_FAILURE);

            *bt = b;
            bt->next = NULL;

            if (bptr == NULL)
                bptr = bt;
            else
                bl->next = bt;
            bl = bt;
        }
        fclose(fp);
    }

    fp = fopen("students.dat", "rb");
    if (fp != NULL)
    {
        while (fread(&s, sizeof(ST), 1, fp) == 1)
        {
            st = malloc(sizeof(ST));
            if (st == NULL)
                exit(EXIT_FAILURE);

            *st = s;
            st->next = NULL;

            if (sptr == NULL)
                sptr = st;
            else
                sl->next = st;
            sl = st;
        }
        fclose(fp);
    }
}
