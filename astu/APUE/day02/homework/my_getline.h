/*************************************************************************
        > File Name: my_getline.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月04日 星期二 20时00分57秒
 ************************************************************************/

#ifndef _MY_GETLINE_H
#define _MY_GETLINE_H

#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

extern ssize_t my_getline(char **lineptr, size_t *n, int fd);

#endif
