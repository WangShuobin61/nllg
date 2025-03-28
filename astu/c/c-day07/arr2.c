/*************************************************************************
        > File Name: arr2.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月09日 星期四 09时45分26秒
 ************************************************************************/

#include <stdio.h>
#include <limits.h>
#include <time.h>
#include <stdlib.h>
void bubbleSort(int arr[]); 
int main(void)
{
    int i,max=INT_MIN,min=INT_MAX;
    float n = 0;
    int arr[20];
    // 使用当前时间作为随机数种子
    srand(time(NULL));
    // 生成随机数并存入数组
    for (int i = 0; i < 20; i++) {
        // 生成范围在 -1000 到 1000 的随机数
        arr[i] = (rand() % 2001) - 1000;
    }
    for(i=0;i<20;i++){
        printf("%d ",arr[i]);
    }
    printf("\n");
    for(i=0;i<20;i++){
        max = arr[i]>max?arr[i]:max;
        min = arr[i]<min?arr[i]:min;
        n += arr[i];
    }
    printf("max=%d,min=%d,平均值：%.2f\n",max,min,n/20);
     // 对数组进行排序
    bubbleSort(arr);

    // 打印排序后的数组
    printf("Sorted array: ");
    for (int i = 0; i < 20; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
    
}
void bubbleSort(int arr[]) 
{
    int i, j, temp;
    for (i = 0; i < 19; i++) {
        for (j = 0; j < 20 - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                // 交换 arr[j] 和 arr[j+1]
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}
