/*************************************************************************
        > File Name: chararr.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月09日 星期四 17时17分35秒
 ************************************************************************/

#include <stdio.h>
int main(void)
{
    char arr[] = "hello world";
    char arr2[12] = {"hello world"};
    for(int i =0;arr2[i];i++){
        putchar(arr[i]);
        //printf("%c",arr2[i]);
    }
    printf("\n");
    puts(arr);
    return 0;
}
