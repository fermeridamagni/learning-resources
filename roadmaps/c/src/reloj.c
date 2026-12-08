#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

int main() {
    time_t t;
    struct tm *tm_info;

    while (1) {
        time(&t);
        tm_info = localtime(&t);
        printf("%02d:%02d:%02d\n", tm_info->tm_hour, tm_info->tm_min, tm_info->tm_sec);
        sleep(1);
    }

    return 0;
}
