#include "header.h"

void display_books(void)
{
    BOOK *temp = bptr;
    int i = 1;

    if (temp == NULL)
    {
        printf("\nNo books in the library!\n");
        return;
    }

    printf("\n%-5s | %-10s | %-25s | %-20s | %-20s | %-10s | %-19s\n",
           "Si.No", "Book ID", "Book Name", "Author", "Topic", "Status", "Entry Date");
    printf("-----------------------------------------------------------------------------------------------------------------------------\n");

    while (temp != NULL)
    {
        printf("%-5d | %-10s | %-25.25s | %-20.20s | %-20s | %-10s | ",
               i++, temp->book_id, temp->book_name, temp->author,
               temp->topic, temp->available ? "Available" : "UNAVAILABLE");
        print_date(temp->entry_date);
        printf("\n");
        temp = temp->next;
    }
}
