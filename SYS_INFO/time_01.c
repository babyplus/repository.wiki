#include<time.h>
#include <stdio.h>
#include <string.h>

void main(){
    time_t timep;
    memset(&timep, 0, sizeof(time_t));
    timep = time(NULL);
    printf("time: %s", ctime(&timep));
    struct tm tm;
    memset(&tm, 0, sizeof(struct tm));
    localtime_r(&timep, &tm);
    printf("time: %i-%i-%i\n", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}
