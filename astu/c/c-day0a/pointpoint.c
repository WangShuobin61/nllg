/*************************************************************************
        > File Name: pointpoint.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月14日 星期二 16时28分21秒
 ************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int get_memory(char **p);
int main(void)
{
    char *ptr;
    get_memory(&ptr);
    memcpy(ptr,"vmware workstation",strlen("vmware workstation"));
    puts(ptr);
    free(ptr);
    ptr = NULL;
    return 0;
}
int get_memory(char **p)
{
    *p = malloc(100);
    memset(*p,'\0',100);
    return 0;
}
