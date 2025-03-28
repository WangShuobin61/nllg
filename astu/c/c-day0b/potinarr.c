/*************************************************************************
        > File Name: potinarr.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月15日 星期三 11时35分41秒
 ************************************************************************/

#include <stdio.h>
int main(int argc, char **argv)
{
    char* arr[5] = {"hello","world","vmware","17","ubuntu"};
    int i;
    char** p = arr;
    for (i = 0; i < 5; i++){
        puts(arr[i]);
    }
    for(i = 0;i<argc;i++){
        puts(argv[i]);
    }
    return 0;
}
