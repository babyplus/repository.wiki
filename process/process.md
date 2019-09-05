## 进程  

* 进程就是程序的一次运行过程
* 进程控制块PCB（process control block），内核中专门用来管理一个进程的数据结构
* 多进程调度，宏观上的并行和微观上的串行
* 现代操作系统最小的调度单元是线程  
  
### 终止处理函数  

注册多个进程终止处理函数。先注册的后执行  

```
#include <stdio.h>
#include <stdlib.h>

void funcA ()
{
   printf("这是函数A\n");
}

void funcB ()
{
   printf("这是函数B\n");
}

int main ()
{
   /* 注册终止函数 */
   atexit(funcA);
   atexit(funcB);
   
   printf("启动主程序...\n");

   printf("退出主程序...\n");

   return(0);
}
```  

### 子进程  

如果操作系统需要一个新进程来运行一个程序，那么操作系统会用一个现有的进程来复制生成一个新的进程。子进程有自己独立的PCB，子进程被内核同等调度。

```
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
int main()
{
  pid_t pid;
  int count = 0;
  pid = fork();
  if(pid<0)
  {
    perror("fork()");
    exit(1);
  }
  else if(pid>0)
  {
   count += 2;
   printf("this is the father process.\n");
   printf("pid is %d,fork return %d\n",getpid(),pid);
   //getpid()函数是返回当前进程的pid
   printf("count = %d\n",count);
  }
  else
  {
   count++;
   printf("this is the child  process.\n");
   printf("pid is %d,fork return %d\n",getpid(),pid);
   printf("count = %d\n",count);
  }
  return 0;
}
```  
fork   

* 子进程拷贝父进程的数据段，代码段
* 父子进程的执行次序不确定  
  
  
```
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
int g_val=100;//定义一个全局变量
int main()
{
   pid_t pid;
   pid = fork();
   if(pid<0)
   {
     perror("fork()");
     exit(1);
   }
   if(pid==0)
   {
    printf("this is the child process.\n");
    sleep(5);
    g_val = 200;
    printf("g_val= %d\n",g_val);
   }
   else
   {
    printf("this is the father process.\n");
    printf("g_val=%d\n",g_val);
   }
   return 0;
}
```  
vfork  

* 子进程与父进程共享数据段
* 在调用exec 或exit 之前与父进程数据是共享的,**在它调用exec或exit 之后父进程才可能被调度运行**。
* **在调用这两个函数之前子进程依赖于父进程的进一步动作，则会导致死锁**。  
  

```
#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
int g_val=100;//定义一个全局变量
int main()
{
   pid_t pid;
   pid = vfork();
   if(pid<0)
   {
     perror("vfork()");
     exit(1);
   }
   if(pid==0)
   {
    printf("this is the child process.\n");
    sleep(5);
    g_val = 200;
    printf("g_val= %d\n",g_val);
    exit(0);
   }
   else
   {
    printf("this is the father process.\n");
    printf("g_val=%d\n",g_val);
   }
   return 0;
}
```  

### 进程消亡  

* Linux系统设计时规定：每一个进程退出时，操作系统会自动回收这个进程涉及到的所有资源。
* 操作系统只是回收了这个进程工作时消耗的内存和IO，而并没有回收这个进程本身占用的内存。
* 进程本身的8KB内存操作系统不能回收，所以父进程辅助回收。  
  

#### 僵尸进程  

* 子进程先于父进程结束。子进程结束后父进程此时并不一定立即就能帮助子进程“收尸”，在这一段（子进程已经结束且父进程尚未帮其“收尸”）子进程就被称为僵尸进程。
* 子进程除task_struct和栈外其余内存空间皆以清理。
* 父进程可以使用wait或者是waitpid以显式回收子进程的剩余待回收内存资源并且获取子进程退出状态。
* 父进程也可以不使用wait或者waitpid回收子进程，此时父进程结束时一样会回收子进程的剩余待回收内存资源。（这样设计是为了防止父进程忘记显式调用wait、waitpid来回收子进程从而造成内存泄漏）  
  

#### 孤儿进程  

* 父进程先于子进程结束，子进程成为一个孤儿进程。  
* inux系统规定：所有的孤儿进程都自动成为一个特殊进程（进程1，也就是init进程）的子进程。


