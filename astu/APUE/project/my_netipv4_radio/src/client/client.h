#ifndef __CLIENT_H__
#define __CLIENT_H__

#define DEFAULT_PLAYER_CMD "/usr/bin/mpg123 -"//加上"-"表示从标准输入读取数据进行解码

struct client_conf_st
{
    char *rcvport;    // 接收数据的端口
    char *mgroup;     // 多播地址
    char *player_cmd; // 播放器命令
};

extern struct client_conf_st client_conf;// 全局变量，用于存储客户端的配置信息

#endif