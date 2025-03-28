/* ************************************
        > 文件名: client.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-20
        > 创建时间: 21:06:36
 *********************************** */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVER_IP "192.168.42.137"
#define PORT 8081
#define BUFSIZE 1024

int main() {
    struct sockaddr_in server_addr;
    socklen_t addr_len = sizeof(server_addr);
    char buffer[BUFSIZE];
    char filepath[BUFSIZE];

    int udp_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if (udp_socket < 0) {
        perror("socket()");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    printf("请输入文件路径: ");
    fgets(filepath, BUFSIZE, stdin);
    filepath[strcspn(filepath, "\n")] = 0;  // 去除换行符

    sendto(udp_socket, filepath, strlen(filepath), 0,\
            (struct sockaddr *)&server_addr, addr_len);

    memset(buffer, 0, BUFSIZE);
    recvfrom(udp_socket, buffer, BUFSIZE, 0,\
            (struct sockaddr *)&server_addr, &addr_len);

    printf("服务器返回: %s\n", buffer);

    close(udp_socket);
    return 0;}


