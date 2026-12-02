
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* timeConversion(char* s) {

    int hour;
    static char result[9];

    sscanf(s, "%2d", &hour);

    if (strcmp(s + 8, "AM") == 0) {

        if (hour == 12) {
            hour = 0;
        }

    }
    else {

        if (hour != 12) {
            hour = hour + 12;
        }

    }

    sprintf(result, "%02d:%.2s:%.2s",
            hour, s + 3, s + 6);

    return result;
}
