## 随机数  

* 随机数是随机出现，没有任何规律的一组数列  
* 真正的完全随机的数列是不存在的，只是一种理想情况。我们平时要用到随机数时一般只能通过一些算法得到一个伪随机数列。  
* 我们平时说到随机数，基本都指的是伪随机数。  
* 连续多次调用rand函数，可以返回一个伪随机数序列
* srand函数用来设置rand获取的伪随机数序列的种子，在每次执行程序时，先用srand设置一个不同的种子，然后再多次调用rand获取一个伪随机序列，这样每次都得到一个不同的伪随机序列。一般的常规做法是用time函数的返回值来做srand的参数。
* 获取真正的随机数：Linux系统收集系统中的一些随机发生的事件的时间。  


```
#include <stdlib.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    int j, r, nloops;
    unsigned int seed;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <seed> <nloops>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    seed = atoi(argv[1]);
    nloops = atoi(argv[2]);

    srand(seed);
    for (j = 0; j < nloops; j++) {
        r =  rand();
        printf("%d\n", r);
    }

    exit(EXIT_SUCCESS);
}

```
