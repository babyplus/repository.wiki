## 守护进程  

与控制台脱离 

* 子进程要等待父进程退出，成为孤儿进程。
* 子进程使用setsid创建新的会话期，脱离控制台。
* 调用chdir将当前工作目录设置为/ 。
* umask设置为0以取消任何文件权限屏蔽。
* 关闭所有文件描述符。
* 将进程0、1、2定位到/dev/null 。  
  

```
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
void creat_daemon(void);
int main(void)
{
    creat_daemon();
    while(1)
    {
        printf(" i am running\n");
        sleep(1);
    }
    return 0;
}

void creat_daemon(void)
{
    pid_t pid =0;
    
    pid = fork();
    if(pid < 0)
    {
        perror("fork");
        exit(-1);
    }
    if(pid > 0)
    {
        printf("exit\n");
        exit(0);
    }
    pid = setsid();
    if(pid < 0)
    {
        perror("setsid");
        exit(-1);
    }
    chdir("/");
    umask(0);
    int cnt = sysconf(_SC_OPEN_MAX);
    int i = 0;
    for(i = 0; i < cnt; i++)
    {
        close(i);
    }
    open("/dev/null", O_RDWR);
    open("/dev/null", O_RDWR);
    open("/dev/null", O_RDWR);
}

```  

### 单例运行  

最常用的一种方法就是：用一个文件的存在与否来做标志。具体做法是程序在执行之初去判断一个特定的文件是否存在，若存在则表明进程已经在运行，若不存在则表明进程没有在运行。然后运行这个程序时去创建这个文件。当程序结束的时候去删除这个文件即可。  

```
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>

#define FILE     "/tmp/linux_text_single"

void creat_daemon(void);
void delete_file();
int main(void)
{
    int fd = -1;
    fd = open(FILE, O_RDWR|O_TRUNC|O_CREAT|O_EXCL, 0664);
    if ( fd < 0 ) {
        if( errno == EEXIST ) {
	    printf("程序已运行 %d\n", fd);
	    return -1;
	}
    }
    printf("程序运行中\n");
    creat_daemon();
    while(1)
    {
        printf(" 守护进程运行中\n");
        sleep(1);
    }
    return 0;
}

void creat_daemon(void)
{
    pid_t pid =0;
    
    pid = fork();
    if(pid < 0)
    {
        perror("fork");
        exit(-1);
    }
    if(pid > 0)
    {
        printf("exit\n");
        exit(0);
    }
    pid = setsid();
    if(pid < 0)
    {
        perror("setsid");
        exit(-1);
    }
    atexit(delete_file);
    signal(SIGTERM, exit);
    chdir("/");
    umask(0);
//    int cnt = sysconf(_SC_OPEN_MAX);
//    int i = 0;
//    for(i = 0; i < cnt; i++)
//    {
//        close(i);
//    }
//    open("/dev/null", O_RDWR);
//    open("/dev/null", O_RDWR);
//    open("/dev/null", O_RDWR);
}

void delete_file() {
    printf("删除单例标志文件\n");
    remove(FILE);
}

```  
