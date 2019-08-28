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
      printf("计算文件长度: %ld", lseek(fd, 0, SEEK_END)); // #/ 用lseek计算文件长度
  }
  close(fd);    // #/ man 2 close
}
