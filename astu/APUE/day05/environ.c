/*************************************************************************
        > File Name: environ.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月07日 星期五 16时46分37秒
 ************************************************************************/

#include <stdio.h>

extern char **environ;

int main(int argc, char **argv){
    int i;
    for(i=0; environ[i]; i++)
        printf("%s\n", environ[i]);
    return 0;
}
