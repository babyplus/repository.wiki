## time  

内核在开机启动的时候会读取RTC硬件获取一个时间作为初始基准时间，这个基准时间对应一个jiiffies值（这个基准时间换算成jiffies值的方法是：用这个时间减去1970-01-01  00：00：00  +0000（UTC））,然后把这个时间换算成jiffies数值，这个jiffies值作为我们开机时的基准jiffies值存在。然后系统运行时每个时钟节拍的末尾都会给jiffies这个全局变量加1，因此操作系统就使用jiffies这个全局变量记录下来当前时间。当我们需要当前时间点时，就用jiffies这个时间点去计算（计算方法就是先把这个jiffies值对应的时间段计算出来，然后再加上1970-01-01   00：00：00  +0000（UTC）即可得到这个时间点）  

常用的时间相关的API和C库函数有9个：time、ctime、localtime、gmtime、mktime、asctime、strftime、gettimeofday、settimeofday  

![time.jpg](SYS_INFO/time.jpg)  

```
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

```

一个时间节拍的时间取决于操作系统的配置，现代Linux系统一般是10ms或者是1ms。这个时间其实就是调度时间，在内核中用HZ来记录和表示。如果HZ定义为1000，那么时钟节拍就是1/HZ，也就是1ms。  
