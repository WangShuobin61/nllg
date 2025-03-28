/*************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月15日 星期三 19时22分54秒
 ************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sort.h"
int main(int argc, char** argv)
{
    int i;
    for(i = 0; i < argc; i++){
        //puts(argv[i]);
        printf("%s ",*(argv+i));// *(argv+i) == argv[i]
    }
    printf("\n");

    int (*f)()
    sort(argv,argc);

    return 0;
}
