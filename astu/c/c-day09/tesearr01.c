/*************************************************************************
  > File Name: tesearr01.c
  > Author: 逆旅流光
  > Mail: wang2206419334@foxmail.com
  > Created Time: 2025年01月13日 星期一 10时23分47秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SWAP(a, b)\
    do { (a) = (a)^(b);\
        (b) = (b)^(a);\
        (a) = (a)^(b);\
    } while (0)

void bubbleSort(int arr[], int n) {
    int i, j;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                WSAP(arr[j], arr[j + 1]);
            }
        }
    }
}

int main(void)
{   int i,j;
    int arr[4][5];
    srand(time(NULL));

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            arr[i][j] = rand()%100;
        }
    }

    for (i = 0; i < 4; i++) {
        bubbleSort(arr[i], 5);
    }

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 5; j++) {
            printf("%d ", arr[i][j]);
        }
        printf("\n");
    }
    return 0;
}

