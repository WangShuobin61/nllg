/*************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月04日 星期二 20时00分57秒
 ************************************************************************/

#include <stdio.h>
#include "my_getline.h"

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "用法: %s <文件名>\n", argv[0]);
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("打开文件失败");
        return 1;
    }

    char *line = NULL;
    size_t len = 0;
    ssize_t read;

    while ((read = my_getline(&line, &len, fd)) != -1) {
        printf("读取的行长度: %zd\n", read);
        printf("读取的行内容: %s", line);
    }

    if (close(fd) == -1) {
        perror("关闭文件失败");
    }

    free(line);
    return 0;
}

