#include "header.h"

void free_data(void)
{
    BOOK *b;
    ST *s;

    while (bptr != NULL)
    {
        b = bptr;
        bptr = bptr->next;
        free(b);
    }

    while (sptr != NULL)
    {
        s = sptr;
        sptr = sptr->next;
        free(s);
    }
}
