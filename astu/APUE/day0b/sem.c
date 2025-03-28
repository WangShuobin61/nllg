/* ************************************
        > 文件名: sem.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-17
        > 创建时间: 11:20:12
 *********************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/types.h>

int main(void){
    int fd; 
    pid_t pid;
    int i;

    fd = open("/tmp/out",O_CREAT|O_RDWR,0666);
    if(-1 == fd){
        perror("open()");
        exit(1);
    }
    int init = 0;
    if(write(fd,&init,sizeof(int))!=sizeof(int)){
        perror("write()");
        close(fd);
        exit(1);
    }
    for(i = 0;i<20;i++){
        pid = fork();
        if(-1 == pid){
            perror("fork()");
            exit(1);
        }else if(0 == pid){
            int value;
            if(-1 == lseek(fd,0,SEEK_SET)){
                perror("lseek()");
                close(fd);
                exit(1);
            }
            if(read(fd,&value,sizeof(int)) != sizeof(int)){
                perror("read");
                close(fd);
                exit(1);
            }
            value++;
            if(-1 == lseek(fd,0,SEEK_SET)){
                perror("lseek()");
                close(fd);
                exit(1);
            }
            if(write(fd,&value,sizeof(int)) != sizeof(int)){
                perror("write()");
                close(fd);
                exit(1);
            }
            close(fd);
            exit(0);
        }
    }
    for(i=0;i<20;i++){
        wait(NULL);
    }
    if(-1 == lseek(fd,0,SEEK_SET)){
        perror("perror()");
        close(fd);
        exit(1);
    }
    int endnum;
    if(read(fd,&endnum,sizeof(int))!=sizeof(int)){
        perror("read()");
        close(fd);
        exit(1);
    }
    printf("读取/tmp/out:%d\n",endnum);
    close(fd);

    exit(0);
}
