/*************************************************************************
        > File Name: doubao_getline.c
        > Author: 豆包
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月04日 星期二 19时52分02秒
 ************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

// 自定义的getline函数，使用系统IO函数从文件中读取一行文本
// 参数说明：
// lineptr：指向一个字符指针的指针，用于存储读取的行的内存地址。如果传入NULL或指向的内存为空，函数会自动分配内存。
// n：指向一个size_t类型的变量，用于存储当前分配的内存大小。如果传入0，函数会进行初始分配。
// fd：文件描述符，指定要读取的文件。
// 返回值：返回读取的字符数（包括换行符），如果到达文件末尾且没有读取到任何字符，返回 -1。
ssize_t my_getline(char **lineptr, size_t *n, int fd) {
    // 如果lineptr为空或者*lineptr指向的内存为空或者*n为0，则进行初始分配
    if (lineptr == NULL || *lineptr == NULL || *n == 0) {
        *n = 128;  // 初始分配大小为128字节
        // 使用malloc函数分配内存，大小为*n字节
        *lineptr = (char *)malloc(*n);
        // 检查内存分配是否成功
        if (*lineptr == NULL) {
            return -1;  // 内存分配失败，返回 -1
        }
    }

    size_t pos = 0;  // 用于记录当前读取的字符位置
    char c;  // 用于存储从文件中读取的字符

    // 循环从文件中读取字符，直到遇到文件结束符
    while (read(fd, &c, 1) == 1) {
        // 检查当前分配的内存是否足够存储下一个字符
        if (pos + 1 >= *n) {
            // 内存不足，需要重新分配内存，新的大小为原来的两倍
            size_t new_size = *n * 2;
            // 使用realloc函数重新分配内存
            char *new_lineptr = (char *)realloc(*lineptr, new_size);
            // 检查内存重新分配是否成功
            if (new_lineptr == NULL) {
                return -1;  // 内存分配失败，返回 -1
            }
            *lineptr = new_lineptr;  // 更新lineptr指向新分配的内存
            *n = new_size;  // 更新分配的内存大小
        }

        (*lineptr)[pos++] = c;  // 将读取的字符存储到分配的内存中，并将位置指针后移

        // 如果读取到换行符，结束当前行的读取
        if (c == '\n') {
            break;
        }
    }

    // 如果没有读取到任何字符，且已经到达文件末尾，返回 -1
    if (pos == 0) {
        return -1;
    }

    (*lineptr)[pos] = '\0';  // 在字符串末尾添加空字符，使其成为一个有效的C字符串

    return (ssize_t)pos;  // 返回读取的字符数
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "用法: %s <文件名>\n", argv[0]);
        return 1;
    }

    // 打开文件
    int fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        perror("打开文件失败");
        return 1;
    }

    char *line = NULL;  // 用于存储读取的行
    size_t len = 0;  // 用于存储分配的内存大小
    ssize_t read;  // 用于存储读取的字符数

    // 循环调用my_getline函数，直到返回 -1 表示到达文件末尾
    while ((read = my_getline(&line, &len, fd)) != -1) {
        // 打印读取的行的长度
        printf("读取的行长度: %zd\n", read);
        // 打印读取的行的内容
        printf("读取的行内容: %s", line);
    }

    // 关闭文件
    if (close(fd) == -1) {
        perror("关闭文件失败");
        free(line);
        return 1;
    }

    free(line);  // 释放动态分配的内存，避免内存泄漏

    return 0;  // 程序正常结束，返回 0
}
