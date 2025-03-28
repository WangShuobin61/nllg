/*************************************************************************
        > File Name: arrpotin.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月16日 星期四 21时59分29秒
 ************************************************************************/

#include <stdio.h>
void print1(int arr[3][5],int r,int c);
int main(int argc,char** argv)
{   
    int arr[3][5] = {1,2,3,4,5,2,3,4,5,6,3,4,5,6,7};
    print1(arr,3,5);
    return 0;
}
void print1(int arr[3][5],int r,int c)
{
    int i,j;
    for(i=0;i<r;i++){
        for(j=0;j<c;j++){
            printf("%d ",arr[i][j]);
        }
        printf("\n");
    }
}
