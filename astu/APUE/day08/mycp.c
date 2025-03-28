/*************************************************************************
        > File Name: mycp.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月12日 星期三 20时47分21秒
 ************************************************************************/

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

#define BUFSIZE 1024

int main(int argc, char **argv){
    if(argc != 3){
        return -1;
    }
    int source_fd = open(argv[1],O_RDONLY);
    if(source_fd == -1){
        perror("open()");
        return 1;
    }
    int dest_fd = open(argv[2],O_WRONLY|O_CREAT|O_TRUNC,0644);
    if(dest_fd == -1){
        perror("open()");
        close(source_fd);
        return 1;
    }
    char buffer[BUFSIZE];
    ssize_t bytes_read;
    while((bytes_read = read(source_fd, buffer, BUFSIZE))>0){
        if(write(dest_fd, buffer, bytes_read)!=bytes_read){
            perror("写入文件失败");
            close(source_fd);
            close(dest_fd);
            return 1;
        }
    }
    if(bytes_read == -1){
        perror("读取文件失败");
        close(source_fd);
        close(dest_fd);
        return 1;
    }
    close(source_fd);
    close(dest_fd);
    printf("复制长工\n");
    return 0;
}

