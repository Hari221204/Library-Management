#include "header.h"

int calculate_fine(time_t due, time_t returned)
{
    double seconds = difftime(returned, due);
    int late_days;

    if (seconds <= 0)
        return 0;

    late_days = (int)(seconds / 86400);
    if (seconds > late_days * 86400.0)
        late_days++;

    return late_days * FINE;
}
