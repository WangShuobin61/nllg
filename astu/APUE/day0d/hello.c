/* ************************************
        > 文件名: hello.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-19
        > 创建时间: 19:39:47
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 100
#define MAX_MESSAGE_LENGTH 20

// 函数用于生成带有索引的消息
void generate_message(int index, char *message) {
    char num_str[MAX_MESSAGE_LENGTH];
    // 将整数转换为字符串
    snprintf(num_str, sizeof(num_str), "[%d]", index);
    // 拼接字符串
    strcpy(message, num_str);
    strcat(message, "hello world\n");
}

int main() {
    char buffer[MAX_BUFFER_SIZE];
    FILE *fp;
    // 打开文件以写入模式
    fp = fopen("output.txt", "w");
    if (fp == NULL) {
        perror("无法打开文件");
        return 1;
    }

    for (int i = 0; i < 100; i++) {
        // 生成消息
        generate_message(i, buffer);
        // 将消息写入文件
        fputs(buffer, fp);
        // 刷新文件缓冲区
        fflush(fp);
        // 将消息写入标准输出
        fputs(buffer, stdout);
    }

    // 关闭文件
    if (fclose(fp) != 0) {
        perror("无法关闭文件");
        return 1;
    }

    return 0;
}

