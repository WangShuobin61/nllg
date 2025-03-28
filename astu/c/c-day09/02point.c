/*************************************************************************
        > File Name: 02point.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月13日 星期一 15时22分05秒
 ************************************************************************/

#include <stdio.h>
void max_min_array(int *p,int *max,int *min,int n);
int main(void)
{
    int arr[]={1,2,45,65,2,4,67,23};
    int max_value,min_value;
    max_min_array(arr,&max_value,&min_value,sizeof(arr)/sizeof(arr[0]));
    
    printf("max:%d,min:%d",max_value,min_value);
    return 0;
}
void max_min_array(int *p,int *max,int *min,int n)
{
    int i=1;
    *max = *min = p[0];
    while(i<n){
        if(p[i]>*max)
            *max = p[i];
        if(p[i]<*min)
            *min = p[i];
        i++;
    }
}
