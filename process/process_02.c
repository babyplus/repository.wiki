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
