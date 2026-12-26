#include "header.h"

void take_book(void)
{
    int id, choice;
    char name[50], book_id[20];
    char book_name[50], author[50], ch;

    BOOK *book;
    ST *temp, *last, *check;

    if (bptr == NULL)
    {
        printf("No books in the library!\n");
        return;
    }

    printf("\n----- STUDENT LOGIN -----\n");

    printf("Enter student ID: ");

    if (scanf("%d", &id) != 1 || id <= 0)
    {
        printf("Invalid student ID!\n");
        scanf("%*[^\n]");
        return;
    }

    printf("Enter student name: ");

    if (scanf(" %49[^\n]", name) != 1)
        return;

    scanf("%*[^\n]");

    /* Validate student ID and student name */

    check = sptr;

    while (check != NULL)
    {
        if (check->student_id == id)
        {
            if (strcmp(check->student_name, name) != 0)
            {
                printf("\nInvalid student name!\n");
                printf("Access denied!\n");
                return;
            }

            break;
        }

        check = check->next;
    }

    printf("\nStudent login successful!\n");

    /* Issue books to the student */

    do
    {
        display_books();

        printf("\n1. Search by Book ID\n");
        printf("2. Search by Book Name and Author\n");

        /* Validate search option */

        do
        {
            printf("Enter choice: ");

            if (scanf("%d", &choice) != 1)
            {
                if (feof(stdin))
                    return;

                scanf("%*[^\n]");
                choice = 0;
            }

            if (choice != 1 && choice != 2)
                printf("Invalid choice! Enter 1 or 2.\n");

        } while (choice != 1 && choice != 2);

        book = NULL;

        /* Search using book ID */

        if (choice == 1)
        {
            printf("Enter book ID: ");

            if (scanf(" %19s", book_id) != 1)
                return;

            scanf("%*[^\n]");

            book = find_book(book_id);
        }

        /* Search using book name and author */

        else if (choice == 2)
        {
            printf("Enter book name: ");

            if (scanf(" %49[^\n]", book_name) != 1)
                return;

            scanf("%*[^\n]");

            printf("Enter author name: ");

            if (scanf(" %49[^\n]", author) != 1)
                return;

            scanf("%*[^\n]");

            book = bptr;

            while (book != NULL)
            {
                if (strcmp(book->book_name, book_name) == 0 &&
                    strcmp(book->author, author) == 0 &&
                    book->available == 1)
                {
                    break;
                }

                book = book->next;
            }
        }

        /* Check book availability */

        if (book == NULL)
        {
            printf("\nBook not found or unavailable!\n");
        }
        else if (book->available == 0)
        {
            printf("\nBook already issued!\n");
        }
        else
        {
            temp = calloc(1, sizeof(ST));

            if (temp == NULL)
            {
                printf("Memory allocation failed!\n");
                return;
            }

            /* Store student details */

            temp->student_id = id;

            strcpy(temp->student_name, name);
            strcpy(temp->book_id, book->book_id);
            strcpy(temp->book_name, book->book_name);

            /* Automatically generate dates */

            temp->receive_date = time(NULL);

            temp->due_date =
                temp->receive_date + DAYS * 24 * 60 * 60;

            temp->return_date = 0;
            temp->fine = 0;
            temp->next = NULL;

            /* Add student record at the end */

            if (sptr == NULL)
            {
                sptr = temp;
            }
            else
            {
                last = sptr;

                while (last->next != NULL)
                    last = last->next;

                last->next = temp;
            }

            /* Update book availability */

            book->available = 0;

            /* Automatically save updated records */

            save_data();

            printf("\nBook issued successfully!\n");

            display_books();
        }

        printf("\nDo you want to take another book (y/n)? ");

        if (scanf(" %c", &ch) != 1)
            return;

        scanf("%*[^\n]");

    } while (ch == 'y' || ch == 'Y');
}