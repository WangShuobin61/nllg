/*************************************************************************
        > File Name: sort.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月09日 星期四 15时57分50秒
 ************************************************************************/

#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#define N 8
#define SWAP(a,b)\
    do{ (a) = (a)^(b);\
        (b) = (a)^(b);\
        (a) = (a)^(b);\
    } while(0)
int main(void)
{
    int i,j,t,min,max,a,b;
    int arr[N];
    srand(time(NULL));

    //给数组赋随机值,指定0、1两个相同值50，覆盖测试
    arr[1] = arr[0] = 50 ;
    for(i=2;i<N;i++){
        arr[i]=rand() % 100;
    }
    printf("原始数组：");
    for(i=0;i<N;i++){
        printf("%d ",arr[i]);
    }
    printf("\n");

    //选择排序
    printf("选择排序：");
    for(i=0;i<N;i++){
        min = i;
        for(j=i;j<N;j++){
            if(arr[j] <arr[min])
                min = j;
        }
        if(min != i){
            t = arr[min];
            arr[min] = arr[i];
            arr[i] =t;
        }
    }
    for(i=0;i<N;i++){
        printf("%d ",arr[i]);
    }
    printf("\n");
    

    //冒泡排序：
    arr[1] = arr[0] = 50 ;
    for(i=2;i<N;i++){
        arr[i]=rand() % 100;
    }
    printf("原始数组：");
    for(i=0;i<N;i++){
        printf("%d ",arr[i]);
    }
    printf("\n");
    printf("冒泡排序：");
    for(i=0;i<N;i++){
        for(j=0;j<N-i-1;j++){
            if(arr[j] > arr[j+1]){
                SWAP(arr[j],arr[j+1]);

            }
        }
    }
    for(i=0;i<N;i++){
        printf("%d ",arr[i]);
    }
    printf("\n");
    
    //插入排序：
    arr[1] = arr[0] = 50 ;
    for(i=2;i<N;i++){
        arr[i]=rand() % 100;
    }
    printf("原始数组：");
    for(i=0;i<N;i++){
        printf("%d ",arr[i]);
    }
    printf("\n");
    printf("插入排序：");
    for(i=0;i<N;i++){
        min = arr[i];
        for(j=i-1;j>=0;j--){
            if(min>arr[j]){
                break;
            }
            arr[j+1] = arr[j];
        }
        arr[j+1] = min;
    }
    for(i=0;i<N;i++){
        printf("%d ",arr[i]);
    }
    printf("\n");

    return 0;
}
