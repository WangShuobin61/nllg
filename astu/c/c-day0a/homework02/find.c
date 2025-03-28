/*************************************************************************
        > File Name: find.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月14日 星期二 19时41分42秒
 ************************************************************************/

#include <stdio.h>

int find_elm(const int *p, int n, int key)
{
    for(int i = 0; i < n; i++){
        if(p[i]==key){
            return i;
        }
    }
    return -1;
}
