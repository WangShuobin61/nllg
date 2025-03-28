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
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>

int main(void){
    pid_t pid;
    void *ptr;
    int shmid;
    shmid = shmget(IPC_PRIVATE,1024,IPC_CREAT|IPC_EXCL|0600);
    if(-1 == shmid){
        perror("shmget()");
        exit(1);
    }
    pid = fork();
    if(-1 == pid){
        perror("fock()");
        exit(1);
    }
    if(0 == pid){
        //将共享内存映射到虚拟地址空间
        ptr = shmat(shmid,NULL,0);
        memcpy(ptr,"hello world",12);
        shmdt(ptr);
        exit(0);
    }
    wait(NULL);
    ptr = shmat(shmid,NULL,0);
    puts(ptr);
    shmdt(ptr);
    shmctl(shmid,IPC_RMID,NULL);

    exit(0);
}

