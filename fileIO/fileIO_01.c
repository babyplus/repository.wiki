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
