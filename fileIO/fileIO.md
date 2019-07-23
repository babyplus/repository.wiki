## 文件IO

<u>文件平时是存在块设备中的文件系统中的</u>，我们把这种文件叫静态文件。当我们去open打开一个文件时，Linux内核做的操作包括：内核在进程中建立了一个打开文件的数据结构，记录下我们打开的这个文件；内核在内存中申请一段内存，并且将静态文件的内容从块设备中读取到内存中特定地址管理存放（叫动态文件）。


* 块设备本身有读写限制（NandFlash、SD卡等块设备的读写特征），本身对块设备进行操作非常不灵活。
* 内存可以按字节单位来操作，而且可以随机操作（内存就叫RAM，random），很灵活。

### 文件描述符

* 文件描述符其实质是一个数字，这个数字在一个进程中表示一个特定的含义，当我们open打开一个文件时，操作系统在内存中构建了一些数据结构来表示这个动态文件，然后返回给应用程序一个数字作为文件描述符，这个数字就和我们内存中维护这个动态文件的这些数据结构绑定上了，以后我们应用程序如果要操作这个动态文件，只需要用这个文件描述符进行区分。
* 文件描述符就是用来区分一个程序打开的多个文件的。
* 文件描述符的作用域就是当前进程，出了当前进程这个文件描述符就没有意义了。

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
      printf("error\n");
      return -1;
  } else {
      printf("open %d successfully\n", fd);
  }
  close(fd);    // #/ man 2 close
}
```

### 文件读写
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
      printf("error");
      return -1;
  } else {
      printf("open %d successfully", fd);
  }
  ret = read(fd, readBuf, 20);
  if(ret < 0){
      printf("read error!\n");
      return -1;
  }else{
      printf("读取成功:读取了%d个字节,内容是:[%s]\n", ret, readBuf);
  }
  close(fd);    // #/ man 2 close
}
```
```
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
int main(int argc, char *argv[]){
  int fd = -1;     // #/ file descriptor 文件描述符
  char writeBuf[30] = "good good study,day day up\n";//用来缓存要写入的内容
  int ret = 0;
  fd = open("test.txt",  O_RDWR|O_CREAT, 0666);     // #/ man 2 open
  if (-1 == fd){
      printf("error\n");
      return -1;
  } else {
      printf("open %d successfully\n", fd);
      ret = write(fd,writeBuf,strlen(writeBuf));
  }
  close(fd);    // #/ man 2 close
}
```

### open函数的flag参数

* O_RDWR    读写文件
* O_RDONLY   只读文件
* O_WRONLY    只写文件
* O_TRUNC     覆盖文件
* O_APPEND   追加文件
* O_CREAT   创建文件（如果源文件存在则打开，并清空文件内容；如果不存在，则创建一个新的文件）
* O_EXCL|O_CREAT  配合使用时，如果文件存在，则报错提示文件存在；如果不存在，则创建新的文件。
* open函数在使用 O_CREAT标志去创建文件时，可以使用第三个参数来指定文件的权限。mode参数: 权限的3位数字  

```
open("test.txt",O_RDWR|O_CREAT|O_EXCL,0666);
```
 
