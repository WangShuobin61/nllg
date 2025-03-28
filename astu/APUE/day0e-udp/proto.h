/* ************************************
        > 文件名: proto.h
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-20
        > 创建时间: 16:23:38
 *********************************** */

#ifndef _PROTO_H
#define _PROTO_H

#define RCVADDR "10.11.0.147"
#define PORT 2233
#define NAMESIZE 32

struct msg_st{
    int8_t id;
    char name[NAMESIZE];
}__attribute__((packed));

#endif
