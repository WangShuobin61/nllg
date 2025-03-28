#include <stdio.h>
#include <stdlib.h>
//从标准输入中读取一行
ssize_t mygetline(char **lineptr, size_t *n, FILE *stream)
{
    size_t pos = 0;
    int c;
    if (lineptr == NULL || n == NULL){
        return -1;
    }
    if(*lineptr == NULL){
        *n = 128;
        *lineptr = (char *)malloc(*n);
        if(*lineptr == NULL){
            return -1;
        }
    }
    while((c = getc(stream))!= EOF && c!='\n'){
        if(pos+1>=*n){
            *n *= 2;
            char *newptr = (char *)realloc(*lineptr, *n);
            if(newptr == NULL){
                free(*lineptr);
                return -1;
            }
            *lineptr = newptr;
        }
        (*lineptr)[pos++] = (char)c;
    }
    if (pos == 0 && c== EOF){
        return -1;
    }
    (*lineptr)[pos] = '\0';
    return pos;
}
