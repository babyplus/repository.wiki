## 文件信息

inode 是 UNIX 操作系统中的一种数据结构，其本质是结构体，它包含了与文件系统中各个文件相关的一些重要信息。在 UNIX 中创建文件系统时，同时将会创建大量的 inode 。  

* inode 编号
* 用来识别文件类型，以及用于 stat C 函数的模式信息
* 文件的链接数目
* 属主的ID (UID)
* 属主的组 ID (GID)
* 文件的大小
* 文件所使用的磁盘块的实际数目
* 最近一次修改的时间
* 最近一次访问的时间
* 最近一次更改的时间

```
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h> 
#include <string.h>
#define FILE "test.txt"
void main(){
    struct stat statbuf;
    memset(&statbuf, 0, sizeof(statbuf));
    stat(FILE, &statbuf);
    printf("uid %d\n", statbuf.st_uid);
    printf("gid %d\n", statbuf.st_gid);
    printf("gid %d\n", statbuf.st_mode);
}

```
