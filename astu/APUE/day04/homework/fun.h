#ifndef FUN_H
#define FUN_H

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include <dirent.h>

#define BUFSIZE 16

// 函数声明
char file_type(mode_t mode);
int file_mode(mode_t mode, char *buf, int size);
char *file_user_name(uid_t uid);
char *file_group_name(gid_t gid);
void myls(const char *dir_name, int long_format);

#endif
