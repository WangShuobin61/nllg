/*************************************************************************
        > 文件名: proc2.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建时间: 2025年03月14日 星期五 18时42分52秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include "proc.h"

int main(int argc, char **argv){
    int msgid;
    key_t key;
    int i;
    struct data_st rd;
    key = ftok(FLNAME, PRO_ID);
    msgid = msgget(key, 0);
    if(-1 == msgid){
        perror("msgget()");
        exit(1);
    }
    while(1){
        msgrcv(msgid,&rd, MAXSIZE, 0,0);
        printf("mtype:%ld, mtext:%s\n",rd.mtype,rd.text);
    }
    return 0;
}
