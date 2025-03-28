/*************************************************************************
        > File Name: db.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月12日 星期三 20时47分56秒
 ************************************************************************/

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

// 定义缓冲区大小
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    // 检查命令行参数数量是否正确
    if (argc != 3) {
        // 若参数数量不对，输出使用说明并退出程序
        fprintf(stderr, "用法: %s <源文件> <目标文件>\n", argv[0]);
        return 1;
    }

    // 以只读模式打开源文件，返回文件描述符
    int source_fd = open(argv[1], O_RDONLY);
    // 检查是否成功打开源文件
    if (source_fd == -1) {
        // 若打开失败，输出错误信息
        perror("打开源文件失败");
        return 1;
    }

    // 以只写模式打开目标文件，若文件不存在则创建，若存在则截断
    // 权限设置为 0644（用户可读写，组和其他用户可读）
    int dest_fd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    // 检查是否成功打开目标文件
    if (dest_fd == -1) {
        // 若打开失败，输出错误信息并关闭源文件
        perror("打开目标文件失败");
        close(source_fd);
        return 1;
    }

    // 定义缓冲区用于存储从源文件读取的数据
    char buffer[BUFFER_SIZE];
    // 用于存储每次读取的字节数
    ssize_t bytes_read;

    // 循环从源文件读取数据并写入目标文件
    while ((bytes_read = read(source_fd, buffer, BUFFER_SIZE)) > 0) {
        // 检查写入的字节数是否和读取的字节数一致
        if (write(dest_fd, buffer, bytes_read) != bytes_read) {
            // 若不一致，输出写入错误信息并关闭源文件和目标文件
            perror("写入文件失败");
            close(source_fd);
            close(dest_fd);
            return 1;
        }
    }

    // 检查读取过程中是否出现错误
    if (bytes_read == -1) {
        // 若出现错误，输出读取错误信息并关闭源文件和目标文件
        perror("读取文件失败");
        close(source_fd);
        close(dest_fd);
        return 1;
    }

    // 关闭源文件描述符
    close(source_fd);
    // 关闭目标文件描述符
    close(dest_fd);

    // 输出文件复制成功的信息
    printf("文件复制成功。\n");

    return 0;
}
