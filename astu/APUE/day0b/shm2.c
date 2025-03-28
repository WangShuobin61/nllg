/* ************************************
        > 文件名: shm1.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-17
        > 创建时间: 09:51:09
 *********************************** */

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/mman.h>

int main(void){
    pid_t pid;
    void *ptr;
    ptr = mmap(NULL,4096,PROT_READ|PROT_WRITE,MAP_ANONYMOUS|MAP_SHARED,-1,0);
    pid = fork();
    if(-1 == pid){
        perror("fock()");
        exit(1);
    }
    if(0 == pid){
        //将共享内存映射到虚拟地址空间 
        memcpy(ptr,"hello world",12);
        munmap(ptr,4096);
        exit(0);
    }
    wait(NULL);
    puts(ptr);
    munmap(ptr,4096);

    exit(0);
}


