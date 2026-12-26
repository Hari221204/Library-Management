#include "header.h"

void delete_book(void)
{
    BOOK *temp = bptr, *prev = NULL;
    char id[20];
    display_books();

    printf("Enter book ID to delete: ");
    if (scanf(" %19s", id) != 1)
        return;
    scanf("%*[^\n]");

    while (temp != NULL)
    {
        if (strcmp(temp->book_id, id) == 0)
            break;
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Book not found!\n");
        return;
    }

    if (!temp->available)
    {
        printf("Cannot delete an issued book!\n");
        return;
    }

    if (prev == NULL)
        bptr = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("Book deleted successfully!\n");
    display_books();
}
