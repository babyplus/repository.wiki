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
