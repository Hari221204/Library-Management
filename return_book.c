#include "header.h"

void return_book(void)
{
    int id, count = 0, active = 0, i;
    long long total_fine = 0;
    char book_id[20], ch;
    ST *temp, **records;
    BOOK *book;
    time_t returned;

    printf("Enter student ID: ");
    if (scanf("%d", &id) != 1 || id <= 0)
    {
        scanf("%*[^\n]");
        printf("Invalid student ID!\n");
        return;
    }

    /* Check whether the student has any unreturned books. */
    for (temp = sptr; temp != NULL; temp = temp->next)
        if (temp->student_id == id && temp->return_date == 0)
            active++;

    if (active == 0)
    {
        printf("No active borrowed books found!\n");
        return;
    }

    records = malloc((size_t)active * sizeof(*records));
    if (records == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    while (1)
    {
        printf(count == 0 ? "Do you want to return a book (y/n)? " :
               "Do you want to return another book (y/n)? ");
        if (scanf(" %c", &ch) != 1)
            break;
        scanf("%*[^\n]");

        if (ch == 'n' || ch == 'N')
            break;
        if (ch != 'y' && ch != 'Y')
        {
            printf("Invalid choice! Enter y or n.\n");
            continue;
        }

        printf("Enter book ID: ");
        if (scanf(" %19s", book_id) != 1)
            break;
        scanf("%*[^\n]");

        for (temp = sptr; temp != NULL; temp = temp->next)
            if (temp->student_id == id &&
                strcmp(temp->book_id, book_id) == 0 &&
                temp->return_date == 0)
                break;

        if (temp == NULL)
        {
            printf("Active student record not found!\n");
            continue;
        }

        book = find_book(book_id);
        if (book == NULL)
        {
            printf("Book record not found!\n");
            continue;
        }

        returned = time(NULL);
        if (returned == (time_t)-1)
        {
            printf("Unable to read current time!\n");
            continue;
        }

        temp->return_date = returned;
        temp->fine = calculate_fine(temp->due_date, returned);
        book->available = 1;
        records[count++] = temp;
        total_fine += temp->fine;

        save_data();
        printf("\nBook returned successfully in memory.\n");
        printf("Book Name : %s\n", temp->book_name);
        printf("Fine      : Rs.%d\n\n", temp->fine);
    }

    printf("\n+----------------------+----------------------+------------+\n");
    printf("| %-20s | %-20s | %-10s |\n", "Book ID", "Book Name", "Fine (Rs.)");
    printf("+----------------------+----------------------+------------+\n");
    for (i = 0; i < count; i++)
        printf("| %-20.20s | %-20.20s | %-10d |\n", records[i]->book_id, records[i]->book_name, records[i]->fine);
    printf("+----------------------+----------------------+------------+\n");
    free(records);
    printf("\n+------------------------+----------------+\n");
    printf("| RETURN SUMMARY         |                |\n");
    printf("+------------------------+----------------+\n");
    printf("| Books Returned         | %-14d |\n", count);
    printf("| Total Fine (Rs.)       | %-14lld |\n", total_fine);
    printf("+------------------------+----------------+\n");
    if (count > 0 && total_fine == 0)
        printf("No fine applicable.\n");
}
