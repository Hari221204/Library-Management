#include "header.h"

BOOK *bptr = NULL;
ST *sptr = NULL;

int book_count[5] = {0};

int main(void)
{
    int choice, option;

    load_data();

    while (1)
    {
        printf("\n+--------------------------------------+\n");
        printf("|       LIBRARY MANAGEMENT SYSTEM      |\n");
        printf("+--------------------------------------+\n");
        printf("| 1. Add Books                         |\n");
        printf("| 2. Display Books                     |\n");
        printf("| 3. Take Book (Student Login)         |\n");
        printf("| 4. Display Student Records           |\n");
        printf("| 5. Delete Book                       |\n");
        printf("| 6. Modify Book Details               |\n");
        printf("| 7. Return Book                       |\n");
        printf("| 8. Exit                              |\n");
        printf("+--------------------------------------+\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            if (feof(stdin))
            {
                free_data();
                return 0;
            }

            scanf("%*[^\n]");
            printf("Invalid choice!\n");
            continue;
        }

        switch (choice)
        {
            case 1:
                add_end();
                break;

            case 2:
                display_books();
                break;

            case 3:
                take_book();
                break;

            case 4:
                display_records();
                break;

            case 5:
                delete_book();
                break;

            case 6:
                modify_book();
                break;

            case 7:
                return_book();
                break;

            case 8:
                free_data();
                printf("\nThank you!\n");
                return 0;

            default:
                printf("\nInvalid choice!\n");
                continue;
        }

        printf("\n+----------------------+\n");
        printf("| 1. Main Menu         |\n");
        printf("| 2. Exit              |\n");
        printf("+----------------------+\n");

        do
        {
            printf("Enter your choice: ");

            if (scanf("%d", &option) != 1)
            {
                if (feof(stdin))
                {
                    free_data();
                    return 0;
                }

                scanf("%*[^\n]");
                option = 0;
            }

            if (option == 2)
            {
                free_data();
                printf("\nThank you!\n");
                return 0;
            }

            if (option != 1)
                printf("Invalid choice! Try again.\n");

        } while (option != 1);
    }
}