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
