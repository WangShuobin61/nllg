#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <getopt.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <unistd.h>
#include <proto.h>
#include "client.h"

struct client_conf_st client_conf = {
   .rcvport = DEFAULT_RCVPORT,      // 接收端口
   .mgroup = DEFAULT_MGROUP,        // 多播组地址
   .player_cmd = DEFAULT_PLAYER_CMD // 播放器命令
};// 客户端配置

static void PrintfHelp(void){
    printf("-M  --mgroup    指定多播组\r\n");
    printf("-P  --port      指定接受端口\r\n");
    printf("-p  --player    指定播放器\r\n");
    printf("-H  --help      显示帮助\r\n");
    printf("\r\n");
}

static ssize_t writen(int fd, const char *buf, size_t len)// 写数据到文件描述符
                //    描述符             缓冲区        长度
{
    int pos = 0;// 记录已经写入的数据长度
    while (len > 0)// 当还有数据要写入时
    {
        int ret = write(fd, buf + pos, len);// 写入数据：从缓冲区的 pos 位置开始写入，写入 len 个字节
                // 描述符   缓冲区+偏移量  长度
        if (ret < 0)// 写入失败
        {
            if (errno = EINTR)// 可能出现假错
                // errno 是一个全局变量，用于存储最近一次系统调用的错误码
                // EINTR 是一个宏，用于表示中断系统调用的错误码
                // 当系统调用被中断时，errno 会被设置为 EINTR
                // 所以这里判断 errno 是否等于 EINTR，如果是，则继续写入
                continue;
            perror("[client][writen] 写入文件描述符失败");
            return -1;
        }
        len -= ret;// 剩余数据长度减少
        pos += ret;// 已经写入的数据长度增加
    }
    return 0;
}

int main(int argc, char **argv)
{
    int pd[2];// 管道
    pid_t pid;// 进程ID
    int opt;// 选项
    int sd;// 套接字描述符
    int result;// 结果
    int index = 0;// 选项索引
    struct sockaddr_in laddr;// 本地地址
    struct sockaddr_in raddr;// 远程地址
    struct sockaddr_in serveraddr;// Server地址
    socklen_t serveraddr_len;// Server地址长度
    socklen_t remoteaddr_len;// 远程地址长度
    struct ip_mreqn mreq;// 多播请求
    int choosenid;// 选择的频道ID
    int val;// 选项值
    struct option argarr[] = { // 选项数组：选项名 是否需要参数 选项标志 选项索引
        {"mgroup", 1, NULL, 'M'},//mgroup ：多播组地址
        {"port", 1, NULL, 'P'},//port ：接收端口
        {"player", 1, NULL, 'p'},//player ：播放器命令
        {"help", 0, NULL, 'H'},//help ：帮助
        {NULL, 0, NULL, 0}// 结束标志
    };
    /*
        init(如果有级别高的配置，则忽略级别低的配置)
            级别：默认值 < 配置文件 < 环境变量 < 命令行参数
    */
    while (1)
    {
        opt = getopt_long(argc, argv, "M:P:p:H", argarr, &index);
        // 解析命令行参数    选项数组   选项字符串        选项索引
        if (opt < 0 )
            break;
        switch (opt){
            case 'M':
                client_conf.mgroup = optarg;
                break;
            case 'P':
                client_conf.rcvport = optarg;
                break;
            case 'p':
                client_conf.player_cmd = optarg;
                break;
            case 'H':
                PrintfHelp();
                exit(0);
            default:
                printf("输入错误\n");
                PrintfHelp();
                abort();// 终止程序
                break;
        }
    }
    printf("[client] getopt 命令行参数解析成功：++++++++++\n");

    sd = socket(AF_INET, SOCK_DGRAM, 0);// 创建套接字
             // 地址族    套接字类型    协议
    if (sd < 0){
        perror("[client][main] 获取套接字失败");
        exit(1);
    }
    printf("[client] socker 获取套接字成功：++++++++++\n");

    result = inet_pton(AF_INET, client_conf.mgroup, &mreq.imr_multiaddr);// 转换多播组地址
                // 地址族    多播组地址    多播请求结构体
    if (result < 0){
        perror("[client][main] inet_pton 多播组地址转换失败");
        exit(1);
    }
    result = inet_pton(AF_INET, "0.0.0.0", &mreq.imr_address);// 转换本地地址
                // 地址族    本地地址    多播请求结构体
    if (result < 0)
    {
        perror("[client][main] inet_pton 本地地址转换失败");
        exit(1);
    }
    mreq.imr_ifindex = if_nametoindex("ens33");// 获取网络接口索引
                // 网络接口名称
    result = setsockopt(sd, IPPROTO_IP, IP_ADD_MEMBERSHIP, &mreq, sizeof(mreq));// 加入多播组
                // 套接字描述符    协议    选项    多播请求结构体    多播请求结构体大小
    if (result < 0){
        perror("[client][main] setsockopt 加入多播组失败");
        exit(1);
    }
    val = 1;// 设置多播循环
    result = setsockopt(sd, IPPROTO_IP, IP_MULTICAST_LOOP, &val, sizeof(val));// 设置多播循环
                // 套接字描述符    协议    选项    选项值    选项值大小
    if (result < 0){
        perror("[client][main] setsockopt 设置多播循环失败");
        exit(1);
    }
    printf("[client] setsockopt 设置多播循环成功：++++++++++\n");

    laddr.sin_family = AF_INET;// 设置地址族
    laddr.sin_port = htons(atoi(client_conf.rcvport));// 设置端口
    result = inet_pton(AF_INET, "0.0.0.0", &laddr.sin_addr.s_addr);// 转换本地地址
                // 地址族    本地地址    本地地址结构体
    if (result < 0){
        perror("[client][main] inet_pton 本地地址转换失败");
        exit(1);
    }
    result = bind(sd, (void *)&laddr, sizeof(laddr));// 绑定套接字
                // 套接字描述符    本地地址结构体    本地地址结构体大小
    if (result < 0){
        perror("[client][main] bind 绑定套接字失败");
        exit(1);
    }
    printf("[client] bind 绑定套接字成功：++++++++++\n");

    result = pipe(pd);// 创建管道
    if (result < 0){
        perror("[client][main] pipe 创建管道失败");
        exit(1);
    }
    printf("[client] pipe 创建管道成功：++++++++++\n");
    
    pid = fork();// 创建子进程
    if (pid < 0){
        perror("[client][main] fork 创建子进程失败");
        exit(1);
    }
    if (pid == 0){// 子进程
        printf("[client] child:进入子进程：++++++++++\n");
        close(sd);// 关闭套接字
        close(pd[1]);// 关闭写端
        dup2(pd[0], 0);// 将管道读端重定向到标准输入
        if (pd[0] > 0){ // 如果管道读端大于0 意味着管道读端是打开的
            close(pd[0]);// 关闭读端 因为管道读端已经被重定向到标准输入了，所以不需要再使用了
        }
        printf("[client] child:开始播放：++++++++++\n");
        execl("/bin/sh", "sh", "-c", client_conf.player_cmd, NULL);// 执行播放器
                // 路径    文件名    参数    参数    参数          
        perror("[client][main] execl 执行播放器失败");
        exit(1);
    }
    else{// 父进程
        // 收节目单
        struct msg_list_st *msg_list;// 节目单结构体
        msg_list = malloc(MSG_LIST_MAX);// 分配内存
        if (msg_list == NULL){
            perror("[client][main] malloc 分配内存失败");
            exit(1);
        }
        int len;// 长度
        printf("[client] parent:开始接收数据：++++++++++\n");
        serveraddr_len = sizeof(serveraddr);// 初始化Server地址长度
        while (1){
            len = recvfrom(sd, msg_list, MSG_LIST_MAX, 0, (void *)&serveraddr, &serveraddr_len);// 接收数据 
            //    套接字描述符    节目单结构体    节目单结构体大小    远程地址结构体    远程地址结构体大小 recvfrom 是一个阻塞函数，会一直等待数据到达 
            if (len < sizeof(struct msg_list_st)){
                fprintf(stderr, "[client][main] parent: 消息太小\n");
                continue;
            }
            if (msg_list->chnid != LIST_CHANNEL_ID){
                fprintf(stderr, "[client][main] parent: chnid 不匹配\n");
                continue;
            }
            break;
        }
        // 打印节目单，选择频道
        struct msg_list_entry_st *pos;
        for (pos = msg_list->entry; (char *)pos < ((char *)msg_list) + len; pos = (struct msg_list_entry_st *)((char *)pos + ntohs(pos->len))) // 遍历节目单结构体 
        {
            printf("[client][main] print channel: %d:%s\n", pos->chnid, pos->desc);
        }
        free(msg_list);// 释放内存
        puts("[client][main] parent: 请输入：");
        int retval = 0;// 结果
        while (retval < 1){
            retval = scanf("%d", &choosenid);// 输入频道ID
        }
        // 收频道包，发送给子进程
        fprintf(stdout, "choosenid = %d\n", choosenid);// 向标准输出打印频道ID
        struct msg_channel_st *msg_channel;// 频道结构体
        msg_channel = malloc(MSG_CHANNEL_MAX);// 分配内存
        if (msg_channel == NULL){
            perror("[client][main] parent: malloc 分配内存失败");
            exit(1);
        }
        remoteaddr_len = sizeof(raddr);// 初始化远程地址长度
        while (1){
            len = recvfrom(sd, msg_channel, MSG_CHANNEL_MAX, 0, (void *)&raddr, &remoteaddr_len);// 接收数据
            //    套接字描述符    频道结构体    频道结构体大小    远程地址结构体    远程地址结构体大小
            if (raddr.sin_addr.s_addr!= serveraddr.sin_addr.s_addr || raddr.sin_port!= serveraddr.sin_port){
                fprintf(stderr, "[client][main] parent: 远程地址不正确，不是来自节目单的地址\n");
                continue;
            }
            if (len < sizeof(struct msg_channel_st)){
                fprintf(stderr, "[client][main] parent: 忽略，消息太小\n");
                continue;
            }
            if (msg_channel->chnid == choosenid){
            
                fprintf(stdout, "[client][main] 收到频道包：%d\n", msg_channel->chnid);  // 添加逗号分隔参数
                result = writen(pd[1], (char *)msg_channel->data,  len - sizeof(chnid_t));// 写入管道  
                if (result < 0)
                {
                    perror("[client][main] writen 写入管道失败");
                    exit(1);    
                }
            }
        }
        free(msg_channel);// 释放内存
        close(sd);// 关闭套接字
    }
    exit(0);// 退出程序
}