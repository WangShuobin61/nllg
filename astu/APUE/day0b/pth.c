/* ************************************
        > 文件名: pth.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-17
        > 创建时间: 17:06:12
 *********************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>

static void *thr_job(void *s);

int main(void){
    pthread_t tid;
    int err;

    err = pthread_create(&tid,NULL,thr_job,NULL);
    if(err){
        fprintf(stderr,"pthread_create():%s",strerror(err));
        exit(1);
    }
    while(1){
        write(1,"*",1);
        sleep(1);
    }

    return 0;
}
static void *thr_job(void *s){
    while(1){
        write(1,"!",1);
        sleep(1);
    }
}
