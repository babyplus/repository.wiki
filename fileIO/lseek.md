## 文件指针

* 当我们要对一个文件进行读写时，一定需要先打开这个文件，所以我们读写的所有文件都是动态文件。动态文件在内存中的形态就是文件流的形式。
* 通过文件指针来表征正在操作的位置。
* 文件指针，就是我们文件管理表这个结构体里面的一个指针。所以文件指针其实是vnode中的一个元素。这个指针表示当前我们正在操作文件流的哪个位置。这个指针不能被直接访问，linux系统用lseek函数来访问这个文件指针。

```
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
int main(int argc, char *argv[]){
  int fd = -1;     // #/ file descriptor 文件描述符
  char readBuf[100] = {0};
  int ret = 0;
  fd = open("test.txt",  O_RDWR);     // #/ man 2 open
  if (-1 == fd){
      perror("error");
      return -1;
  } else {
      printf("open %d successfully", fd);
  }
  lseek(fd, 3, SEEK_SET); // #/ man 3 lseek
  ret = read(fd, readBuf, 20);
  if(ret < 0){
      perror("read error!\n");
      return -1;
  }else{
      printf("读取成功:读取了%d个字节,内容是:[%s]\n", ret, readBuf);
  }
  close(fd);    // #/ man 2 close
}
```
### 用lseek计算文件长度
```
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
int main(int argc, char *argv[]){
  int fd = -1;     // #/ file descriptor 文件描述符
  fd = open("test.txt",  O_RDWR);     // #/ man 2 open
  if (-1 == fd){
      perror("error");
      return -1;
  } else {
      printf("计算文件长度: %d", lseek(fd, 0, SEEK_END)); // #/ 用lseek计算文件长度
  }
  close(fd);    // #/ man 2 close
}
```
### 用lseek构建空洞文件

* 空洞文件就是这个文件中有一段是空的。
* 普通文件中间是不能有空的，因为我们write时文件指针是依次从前到后去移动的，不可能绕过前面直接到后面。
* 我们打开一个文件后，用lseek往后跳过一段，再write写入一段，就会构成一个空洞文件。
* 空洞文件方法对多线程共同操作文件是及其有用的。有时候我们创建一个很大的文件，如果从头开始依次构建时间很长。有一种思路就是将文件分为多段，然后多线程来操作每个线程负责其中一段的写入。其概念就像修公路是一个道理。

```
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
int main(int argc, char *argv[]){
  int fd = -1;     // #/ file descriptor 文件描述符
  char writeBuf[10] = "good good\n";//用来缓存要写入的内容
  int ret = 0;
  fd = open("test.txt",  O_RDWR|O_CREAT, 0666);     // #/ man 2 open
  if (-1 == fd){
      perror("error\n");
      return -1;
  } else {
      lseek(fd, 80, SEEK_SET); //空洞文件，用于多线程分段操作
      printf("open %d successfully\n", fd);
      ret = write(fd,writeBuf,strlen(writeBuf));
  }
  close(fd);    // #/ man 2 close
}
```
