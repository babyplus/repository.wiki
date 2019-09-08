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


