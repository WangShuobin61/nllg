/*************************************************************************
        > 文件名: pfd.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建时间: 2025年03月14日 星期五 10时20分52秒
 ************************************************************************/

#include <stdio.h>

#define BUFSIZE 1024

int main(void){
    
    int pfd[2] = {};
    pid_t pid;
    pid = fork();
    if(-1 == pid){
        perror("fork()");
        exit(1);
    }
    if(0 == pid){
        int ret;
        char buf[BUFSIZE] = {};
        close(pfd[1]);
        while(1){
            ret = read(ptf[0],buf,BUFSIZE);
            if(-1 == ret){
                perror("read()");
                exit(1);
            }
            if(0 == ret){
                break;
            }
            write(1,buf,ret);
        }
        close(pfd[0]);
        exit(0);
    }
    close(pfd[0]);
    sleep(1);
    write(pfd[1],"hello world",11);
    sleep(1);
    close(pfd[1]);
    wait(NULL);
    return 0;
}
