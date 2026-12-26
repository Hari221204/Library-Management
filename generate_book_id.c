#include "header.h"
#include <limits.h>

int generate_book_id(BOOK *temp, int choice)
{
    const char *topics[] = {"C Programming", "Embedded Systems",
                            "Python", "Electronics", "Others"};
    const char *prefix[] = {"C", "EMB", "PY", "ECE", "OTH"};

    if (choice < 1 || choice > 5)
    {
        printf("Invalid topic!\n");
        return 0;
    }

    choice--;
    if (book_count[choice] == INT_MAX)
    {
        printf("No more IDs for this topic!\n");
        return 0;
    }
    strcpy(temp->topic, topics[choice]);
    book_count[choice]++;
    snprintf(temp->book_id, sizeof(temp->book_id),
             "%s%03d", prefix[choice], book_count[choice]);
    return 1;
}
