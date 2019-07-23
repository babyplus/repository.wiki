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
