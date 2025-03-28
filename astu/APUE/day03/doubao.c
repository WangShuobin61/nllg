/*************************************************************************
        > File Name: doubao.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月05日 星期三 14时35分42秒
 ************************************************************************/

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>

// 定义存储文件权限信息的缓冲区大小
#define BUFSIZE	16

// 函数声明：根据文件的模式信息返回文件的类型字符
char file_type(mode_t mode);
// 函数声明：根据文件的模式信息将文件的权限信息存储到指定的缓冲区中
int file_mode(mode_t mode, char *buf, int size);

// 主函数，程序的入口点
int main(int argc, char *argv[])
{
    // 定义一个stat结构体变量，用于存储文件的状态信息
    struct stat res;
    // 定义一个字符数组，用于存储文件的权限信息，初始化为空
    char str[BUFSIZE] = {};

    // 检查命令行参数的数量，如果少于2个（即没有提供文件名），则程序异常退出
    if (argc < 2)
        return 1;

    // 调用stat函数获取命令行参数指定的文件的状态信息，并存储在res结构体中
    // 如果调用失败，使用perror输出错误信息并返回1
    if (-1 == stat(argv[1], &res)) {
        perror("stat()");
        return 1;
    }

    // 调用file_mode函数将文件的权限信息存储到str数组中
    file_mode(res.st_mode, str, BUFSIZE);
    // 输出文件的类型字符、权限信息和文件名
    printf("%c%s %s\n", file_type(res.st_mode), str, argv[1]);

    // 程序正常退出，返回0
    return 0;
}

// 函数定义：根据文件的模式信息返回文件的类型字符
char file_type(mode_t mode)
{
    // 定义一个字符变量，用于存储文件的类型字符
    char res;

    // 通过按位与操作提取文件的类型信息
    switch (mode & S_IFMT) {
        // 如果是普通文件，将类型字符设为'-'
        case S_IFREG:
            res = '-';
            break;
        // 如果是目录文件，将类型字符设为'd'
        case S_IFDIR:
            res = 'd';
            break;
        // 此处省略了其他5种文件类型的处理
        // 可以根据需要添加更多的case分支来处理不同类型的文件
        // ...
        // 如果文件类型无法识别，将类型字符设为'?'
        default:
            res = '?';
            break;
    }

    // 返回文件的类型字符
    return res;
}

// 函数定义：根据文件的模式信息将文件的权限信息存储到指定的缓冲区中
int file_mode(mode_t mode, char *buf, int size)
{
    // 定义一个包含9个权限掩码的数组，分别表示用户、组和其他用户的读、写、执行权限
    int mode_value[] = {S_IRUSR, S_IWUSR, S_IXUSR, S_IRGRP, 
                        S_IWGRP, S_IXGRP, S_IROTH, S_IWOTH, S_IXOTH};
    // 定义一个循环变量
    int i;

    // 检查缓冲区的大小是否足够存储权限信息，如果不足则返回-1
    if (size < 10)
        return -1;
    // 将缓冲区初始化为"rwxrwxrwx"，表示所有权限都开启
    strcpy(buf, "rwxrwxrwx");

    // 遍历权限掩码数组
    for (i = 0; i < 9; i++) {
        // 检查文件的权限模式是否包含当前权限掩码
        // 如果不包含，则将缓冲区中相应位置的字符改为'-'
        if (!(mode & mode_value[i]))
            buf[i] = '-';
    }

    // 操作成功，返回0
    return 0;
}

