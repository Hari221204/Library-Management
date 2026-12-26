#include "header.h"

void add_end(void)
{
    BOOK *temp, *last;
    int choice, copies, i;
    char name[50], author[50], ch;

    do
    {
        printf("\n1. C Programming\n");
        printf("2. Embedded Systems\n");
        printf("3. Python\n");
        printf("4. Electronics\n");
        printf("5. Others\n");

        printf("Select book topic: ");
        if (scanf("%d", &choice) != 1)
            return;

        if (choice < 1 || choice > 5)
        {
            printf("Invalid topic!\n");
            return;
        }

        printf("Enter book name: ");
        if (scanf(" %49[^\n]", name) != 1)
            return;
        scanf("%*[^\n]");

        printf("Enter author name: ");
        if (scanf(" %49[^\n]", author) != 1)
            return;
        scanf("%*[^\n]");

        printf("Enter number of copies: ");
        if (scanf("%d", &copies) != 1)
            return;

        if (copies <= 0)
        {
            printf("Invalid number of copies!\n");
            return;
        }

        for (i = 0; i < copies; i++)
        {
            temp = calloc(1, sizeof(BOOK));

            if (temp == NULL)
                break;

            if (!generate_book_id(temp, choice))
            {
                free(temp);
                break;
            }

            strcpy(temp->book_name, name);
            strcpy(temp->author, author);

            temp->available = 1;
            temp->entry_date = time(NULL);
            temp->next = NULL;

            if (bptr == NULL)
                bptr = temp;
            else
            {
                last = bptr;

                while (last->next != NULL)
                    last = last->next;

                last->next = temp;
            }
        }

        if (i == copies)
            printf("\nBooks added successfully!\n");
        else
            printf("\nOnly %d of %d copies added!\n", i, copies);

        printf("\nDo you want to add another book (y/n)? ");
        if (scanf(" %c", &ch) != 1)
            return;
        scanf("%*[^\n]");

    } while (ch == 'y' || ch == 'Y');
}