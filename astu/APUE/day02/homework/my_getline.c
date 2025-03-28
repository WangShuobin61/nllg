/*************************************************************************
        > File Name: my_getline.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月04日 星期二 19时59分25秒
 ************************************************************************/

#include <stdio.h>
#include "my_getline.h"

ssize_t my_getline(char **lineptr, size_t *n, int fd) {
    if (lineptr == NULL || n == NULL) {
        return -1;
    }

    if (*lineptr == NULL || *n == 0) {
        *n = 128;
        *lineptr = (char *)malloc(*n);
        if (*lineptr == NULL) {
            return -1;
        }
    }

    size_t pos = 0;
    char c;
    ssize_t bytes_read;

    while ((bytes_read = read(fd, &c, 1)) == 1) {
        if (pos + 1 >= *n) {
            size_t new_size = *n * 2;
            char *new_lineptr = (char *)realloc(*lineptr, new_size);
            if (new_lineptr == NULL) {
                return -1;
            }
            *lineptr = new_lineptr;
            *n = new_size;
        }

        (*lineptr)[pos++] = c;
        if (c == '\n') {
            break;
        }
    }

    if (pos == 0 && bytes_read == 0) {
        return -1;  // 完全没有读取到内容
    }

    (*lineptr)[pos] = '\0';
    return (ssize_t)pos;
}
