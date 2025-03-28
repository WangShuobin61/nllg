/*************************************************************************
        > File Name: arr.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月09日 星期四 09时19分56秒
 ************************************************************************/

#include <stdio.h>
int main(void)
{
    int arr1[5];            //未初始化 栈区 值随机
    int arr2[5]={1, 2, 3} ; //初始化 为给定值为0
    int arr3[5];
    int arr4[5]={6};
    int i;
    for(i=0;i<3;i++){
        arr1[i] = i + 1;
    }
    printf("-----------------arr1---------------\n");
    for(i=0;i<5;i++){
        printf("%d ",arr1[i]);
    }
    printf("\n-----------------arr2---------------\n");
    for(i=0;i<5;i++){
        printf("%d ",arr2[i]);
    }
    printf("\n-----------------arr3---------------\n");
    for(i=0;i<5;i++){
        printf("%d ",arr3[i]);
    }
    printf("\n-----------------arr4---------------\n");
    for(i=0;i<5;i++){
        printf("%d ",arr4[i]);
    }
    printf("\n");    
    return 0;
}
