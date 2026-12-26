#include "header.h"

BOOK *find_book(const char *id)
{
    BOOK *temp = bptr;
    while (temp != NULL)
    {
        if (strcmp(temp->book_id, id) == 0)
            return temp;
        temp = temp->next;
    }
    return NULL;
}
