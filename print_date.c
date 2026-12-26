#include "header.h"

void print_date(time_t t)
{
    char buffer[30];
    struct tm *tm_info;

    if (t == 0)
    {
        printf("%-19s", "Not Returned");
        return;
    }

    tm_info = localtime(&t);

    strftime(buffer, sizeof(buffer),
             "%d-%m-%Y %I:%M %p", tm_info);

    printf("%-19s", buffer);
}