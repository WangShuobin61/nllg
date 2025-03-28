/* ************************************
        > 文件名: server.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-20
        > 创建时间: 21:09:00
 *********************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <signal.h>

#define PORT 8081
#define BUFSIZE 1024

int udp_socket;

int file_exists(const char *filename) {
    struct stat buffer;
    return (stat(filename, &buffer) == 0);
}

// 信号处理函数，处理 SIGTSTP 信号
void sigtstp_handler(int signum) {
    printf("接收到 Ctrl + Z 信号，正在释放端口...\n");
    close(udp_socket);
    exit(EXIT_SUCCESS);
}

int main() {
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char buffer[BUFSIZE];

    udp_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_socket < 0) {
        perror("socket()");
        exit(EXIT_FAILURE);
    }

    int optval = 1;
    if (setsockopt(udp_socket, SOL_SOCKET,\
                SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
        perror("setsockopt()");
        close(udp_socket);
        exit(EXIT_FAILURE);
    }
    signal(SIGTSTP, sigtstp_handler);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(udp_socket, (struct sockaddr *)\
                &server_addr, sizeof(server_addr)) < 0) {
        perror("bind()");
        close(udp_socket);
        exit(EXIT_FAILURE);
    }

    printf("UDP 服务器启动，监听端口 %d...\n", PORT);

    while (1) {
        memset(buffer, 0, BUFSIZE);
        recvfrom(udp_socket, buffer, BUFSIZE, 0,\
                (struct sockaddr *)&client_addr, &addr_len);
        printf("收到文件路径: %s\n", buffer);

        if (file_exists(buffer)) {
            FILE *file = fopen(buffer, "r");
            if (file) {
                memset(buffer, 0, BUFSIZE);
                fread(buffer, 1, BUFSIZE - 1, file);
                fclose(file);
            } else {
                strcpy(buffer, "无法读取文件");
            }
        } else {
            strcpy(buffer, "not have");
        }

        sendto(udp_socket, buffer, strlen(buffer), 0,\
                (struct sockaddr *)&client_addr, addr_len);
        printf("已发送数据: %s\n", buffer);
    }

    close(udp_socket);
    return 0;
}
