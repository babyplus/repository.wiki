#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdio.h> 
#include <string.h>
#define FILE "test.txt"
void main(){
    char *file = FILE;
    struct stat statbuf;
    memset(&statbuf, 0, sizeof(statbuf));
    stat(FILE, &statbuf);
    printf("uid %d\n", statbuf.st_uid);
    printf("gid %d\n", statbuf.st_gid);
    printf("gid %d\n", statbuf.st_mode);
}
