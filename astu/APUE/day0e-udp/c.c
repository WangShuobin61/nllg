/* ************************************
        > 文件名: c.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-20
        > 创建时间: 16:23:38
 *********************************** */

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <inttypes.h>
#include "proto.h"  

int main() {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket()");
        exit(EXIT_FAILURE);
    }
    struct sockaddr_in raddr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT)  
    };
    inet_pton(AF_INET, RCVADDR, &raddr.sin_addr);  
    struct msg_st msg;
    int8_t counter = 0; 
    const char* payload = "hello treacher";  

    while (1) {
        msg.id = counter++;
        strncpy(msg.name, payload, NAMESIZE-1);  
        msg.name[NAMESIZE-1] = '\0';  

        if (sendto(sockfd, &msg, sizeof(msg), 0,
                  (struct sockaddr*)&raddr, sizeof(raddr)) < 0) {
            perror("sendto()");
            break;
        }

        printf("Sent packet %d\n", msg.id);  
        sleep(1);  
    }

    close(sockfd);
    return 0;
}


