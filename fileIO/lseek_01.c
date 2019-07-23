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
