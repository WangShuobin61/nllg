/*************************************************************************
        > File Name: stat.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月05日 星期三 22时02分22秒
 ************************************************************************/

#include <stdio.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <pwd.h>
#include <grp.h>
#include <dirent.h>

#define BUFSIZE 16

// 获取文件类型字符
char file_type(mode_t mode) {
    switch (mode & S_IFMT) {
        case S_IFREG:
            return '-';
        case S_IFDIR:
            return 'd';
        case S_IFLNK:
            return 'l';
        case S_IFCHR:
            return 'c';
        case S_IFBLK:
            return 'b';
        case S_IFSOCK:
            return 's';
        case S_IFIFO:
            return 'p';
        default:
            return '?';
    }
}

// 获取文件所属组名
char *file_group_name(gid_t gid) {
    struct group *gr = getgrgid(gid);
    static char buf[BUFSIZE];
    if (gr == NULL) {
        snprintf(buf, BUFSIZE, "%d", (int)gid);
        return buf;
    }
    return gr->gr_name;
}

// 获取文件硬链接数
int file_nlink(nlink_t n) {
    return n;
}

// 获取文件权限字符串
int file_mode(mode_t mode, char *buf, int size) {
    int mode_value[] = {S_IRUSR, S_IWUSR, S_IXUSR, S_IRGRP, S_IWGRP, S_IXGRP, S_IROTH, S_IWOTH, S_IXOTH};
    int i;
    if (size < 10)
        return -1;
    strcpy(buf, "rwxrwxrwx");

    for (i = 0; i < 9; i++) {
        if (!(mode & mode_value[i]))
            buf[i] = '-';
    }

    // 处理特殊权限位
    if (mode & S_ISUID) {
        if (buf[2] == 'x')
            buf[2] = 's';
        else
            buf[2] = 'S';
    }
    if (mode & S_ISGID) {
        if (buf[5] == 'x')
            buf[5] = 's';
        else
            buf[5] = 'S';
    }
    if (mode & S_ISVTX) {
        if (buf[8] == 'x')
            buf[8] = 't';
        else
            buf[8] = 'T';
    }

    return 0;
}

// 获取文件大小
long file_size(off_t size) {
    return size;
}

// 获取文件所有者用户名
char *file_user_name(uid_t uid) {
    struct passwd *pw = getpwuid(uid);
    static char buf[BUFSIZE];
    if (pw == NULL) {
        snprintf(buf, BUFSIZE, "%d", (int)uid);
        return buf;
    }
    return pw->pw_name;
}

// 获取文件修改时间字符串
char *file_mtime(struct timespec st_mtim) {
    static char buf[BUFSIZE];
    struct tm *tmp = localtime(&st_mtim.tv_sec);
    strftime(buf, BUFSIZE, "%m月 %d %H:%M", tmp);
    return buf;
}

// 打印单个文件的详细信息
void print_file_info(const char *path) {
    struct stat res;
    char str[BUFSIZE] = {};

    if (-1 == stat(path, &res)) {
        perror("stat()");
        return;
    }

    file_mode(res.st_mode, str, BUFSIZE);
    printf("%c%s %d %s %s %ld %s %s\n", file_type(res.st_mode), str,
           file_nlink(res.st_nlink), file_user_name(res.st_uid),
           file_group_name(res.st_gid), file_size(res.st_size),
           file_mtime(res.st_mtim), path);
}

// 列出目录内容
void list_directory(const char *dirname) {
    DIR *dir = opendir(dirname);
    if (dir == NULL) {
        perror("opendir");
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0)
            continue;

        char path[1024];
        snprintf(path, sizeof(path), "%s/%s", dirname, entry->d_name);
        print_file_info(path);
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        // 没有指定参数，列出当前目录
        list_directory(".");
    } else {
        for (int i = 1; i < argc; i++) {
            struct stat res;
            if (-1 == stat(argv[i], &res)) {
                perror("stat()");
                continue;
            }
            if (S_ISDIR(res.st_mode)) {
                // 如果是目录，列出目录内容
                list_directory(argv[i]);
            } else {
                // 如果是文件，打印文件信息
                print_file_info(argv[i]);
            }
        }
    }

    return 0;
}

