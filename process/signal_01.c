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
void handler(int);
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
    signal(SIGQUIT, exit);
    struct sigaction act = {0};
    act.sa_handler = handler;
    sigaction(SIGTERM, &act, NULL);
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

void handler(int i) {
    printf("我就喜欢看你看不惯我又干不掉我的样子\n");
}
