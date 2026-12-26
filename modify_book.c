#include "header.h"

void modify_book(void)
{
    char id[20], name[50], author[50];
    BOOK *temp;
    display_books();

    printf("Enter book ID to modify: ");
    if (scanf(" %19s", id) != 1)
        return;
    scanf("%*[^\n]");

    temp = find_book(id);

    if (temp == NULL)
    {
        printf("Book not found!\n");
        return;
    }

    if (!temp->available)
    {
        printf("Cannot modify an issued book!\n");
        return;
    }

    printf("Enter new book name: ");
    if (scanf(" %49[^\n]", name) != 1)
        return;
    scanf("%*[^\n]");

    printf("Enter new author name: ");
    if (scanf(" %49[^\n]", author) != 1)
        return;
    scanf("%*[^\n]");

    strcpy(temp->book_name, name);
    strcpy(temp->author, author);
    printf("Book modified successfully!\n");
    display_books();
}
