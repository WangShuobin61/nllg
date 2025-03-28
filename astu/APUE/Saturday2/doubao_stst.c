/*************************************************************************
        > 文件名: doubao_stst.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建时间: 2025年03月15日 星期六 14时38分40秒
 ************************************************/

#include <stdio.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <pwd.h>
#include <grp.h>

// 定义缓冲区大小，用于存储文件信息相关的字符串
#define BUFSIZE 16

// 函数声明部分，这些函数用于获取文件的不同属性信息
// 获取文件类型字符
char file_type(mode_t mode);
// 获取文件所属组的名称
char *file_group_name(gid_t gid);
// 获取文件的硬链接数
int file_nlink(nlink_t n);
// 将文件权限信息转换为字符串格式
int file_mode(mode_t mode, char *buf, int size);
// 获取文件的大小
long file_size(off_t size);
// 获取文件所有者的用户名
char *file_user_name(uid_t uid);
// 获取文件的修改时间并格式化为字符串
char *file_mtime(struct timespec st_mtim);

int main(int argc, char *argv[])
{
    // 用于存储文件或目录的状态信息
    struct stat res;
    // 用于存储文件权限信息的字符串缓冲区
    char str[BUFSIZE] = {};

    // 检查命令行参数数量，如果小于2个（即没有指定文件名），程序退出并返回错误码1
    if (argc < 2)
        return 1;

    // 调用 stat 函数获取指定文件或目录的状态信息，结果存储在 res 中
    // 如果调用失败，stat 函数返回 -1
    if (-1 == stat(argv[1], &res)) {
        // 输出错误信息，显示 stat 函数调用失败的原因
        perror("stat()");
        return 1;
    }

    // 调用 file_mode 函数，将文件的权限信息转换为字符串形式存储在 str 中
    file_mode(res.st_mode, str, BUFSIZE);
    // 输出文件的详细信息，包括文件类型、权限、硬链接数、所有者、所属组、文件大小、修改时间和文件名
    printf("%c%s %d %s %s %ld %s %s\n", file_type(res.st_mode), str, \
            file_nlink(res.st_nlink), file_user_name(res.st_uid), \
            file_group_name(res.st_gid), file_size(res.st_size), \
            file_mtime(res.st_mtim), argv[1]);

    return 0;
}

// 根据文件的模式信息返回文件类型的字符表示
// - 普通文件
// d 目录
// ? 未知类型
char file_type(mode_t mode)
{
    char res;
    // 通过按位与操作提取文件类型信息
    switch (mode & S_IFMT) {
        case S_IFREG:
            // 普通文件
    res = '-';
         break;
        case S_IFDIR:
            // 目录
            res = 'd';            break;
 // ... 省略5个case
        default:
            // 未知类型
            res = '?';
            break;
    }

    return res;
}

// 将文件的权限信息转换为字符串形式，存储在 buf 中
int file_mode(mode_t mode, char *buf, int size)
{
    // 定义权限标志数组，分别对应所有者、所属组、其他用户的读、写、执行权限
    int mode_value[] = {S_IRUSR, S_IWUSR, S_IXUSR, S_IRGRP, \
    S_IWGRP, S_IXGRP, S_IROTH, S_IWOTH, S_IXOTH};
    int i;

    // 检查缓冲区大小是否足够存储权限信息字符串
    if (size < 10)
        return -1;
    // 初始化权限字符串为 rwxrwxrwx
    strcpy(buf, "rwxrwxrwx");

    // 遍历权限标志数组，检查文件的实际权限
    for (i = 0; i < 9; i++) {
        // 如果文件不具备该权限，则将对应位置的字符置为 -
        if (!(mode & mode_value[i]))
            buf[i] = '-';
    }

    return 0;
}

// 直接返回文件的大小
long file_size(off_t size)
{
    return size;
}

// 直接返回文件的硬链接数
int file_nlink(nlink_t n)
{
    return n;
}

// 根据用户ID获取用户信息，并返回用户名
char *file_user_name(uid_t uid)
{
    // 根据用户ID获取用户信息结构体指针
    struct passwd *pw = getpwuid(uid);
    // 如果获取失败，返回 NULL
    if (NULL == pw)
        return NULL;
    // 返回用户名
    return pw->pw_name;
}

// 根据组ID获取组信息，并返回组名
char *file_group_name(gid_t gid)
{
    // 根据组ID获取组信息结构体指针
    struct group *gr = getgrgid(gid);
    // 如果获取失败，返回 NULL
    if (NULL == gr)
        return NULL;
    // 返回组名
    return gr->gr_name;
}

// 将文件的修改时间格式化为指定格式的字符串并返回
char *file_mtime(struct timespec st_mtim)
{
    // 静态字符数组，用于存储格式化后的时间字符串
    static char buf[BUFSIZE] = {};

    // 将时间戳转换为本地时间结构体
    struct tm *tmp = localtime(&st_mtim.tv_sec);
    // 格式化时间字符串，格式为 "月 日 时:分"
    strftime(buf, BUFSIZE, "%m月 %d %H:%M", tmp);

    return buf;
}
