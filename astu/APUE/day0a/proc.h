/*************************************************************************
        > 文件名: proc.h
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建时间: 2025年03月14日 星期五 15时08分41秒
 ************************************************************************/

#ifndef _PROC_H
#define _PROC_H

#define FLNAME "/etc/passwd"
#define PRO_ID 1
#define MAXSIZE 128

struct data_st{
    long mtype;
    char text[MAXSIZE];
};

#endif
