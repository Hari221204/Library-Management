#include "header.h"

void display_records(void)
{
    ST *temp = sptr;
    ST **records, *swap;

    int id, count = 0, i, j;
    char fine[20];

    char line[] =
        "+-------+---------------------+------------+"
        "------------------+------------+----------------------+"
        "---------------------+---------------------+----------+";

    printf("Enter student ID (0 for all records): ");

    if (scanf("%d", &id) != 1)
        return;

    /* Count matching student records */

    while (temp != NULL)
    {
        if (id == 0 || temp->student_id == id)
            count++;

        temp = temp->next;
    }

    if (count == 0)
    {
        printf("\nNo student records found!\n");
        return;
    }

    /* Allocate memory for student record pointers */

    records = malloc(count * sizeof(ST *));

    if (records == NULL)
    {
        printf("Memory allocation failed!\n");
        return;
    }

    /* Store matching record addresses */

    temp = sptr;
    i = 0;

    while (temp != NULL)
    {
        if (id == 0 || temp->student_id == id)
        {
            records[i] = temp;
            i++;
        }

        temp = temp->next;
    }

    /* Sort records based on receiving date */

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (records[j]->receive_date <
                records[j + 1]->receive_date)
            {
                swap = records[j];
                records[j] = records[j + 1];
                records[j + 1] = swap;
            }
        }
    }

    /* Display table heading */

    printf("\n%s\n", line);

    printf("| %-5s | %-19s | %-10s | %-16s | "
           "%-10s | %-20s | %-19s | %-19s | %-8s |\n",
           "Si.No",
           "Borrowed Date",
           "Student ID",
           "Student Name",
           "Book ID",
           "Book Name",
           "Due Date",
           "Return Date",
           "Fine");

    printf("%s\n", line);

    /* Display sorted student records */

    for (i = 0; i < count; i++)
    {
        temp = records[i];

        printf("| %-5d | ", i + 1);

        print_date(temp->receive_date);

        printf(" | %-10d | %-16.16s | %-10s | %-20.20s | ",
               temp->student_id,
               temp->student_name,
               temp->book_id,
               temp->book_name);

        print_date(temp->due_date);
        printf(" | ");

        print_date(temp->return_date);
        printf(" | ");

        snprintf(fine, sizeof(fine), "Rs.%d",
                 temp->return_date ? temp->fine :
                 calculate_fine(temp->due_date, time(NULL)));

        printf("%-8s |\n", fine);

        printf("%s\n", line);
    }

    /* Release temporary memory */

    free(records);
}