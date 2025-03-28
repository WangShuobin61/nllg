/**1111111***************************************************************
        > File Name: test11.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月03日 星期五 16时18分09秒
 ************************************************************************/

#include <stdio.h>
int main()
{   
    int num;
    long sum=1;
    printf("请输入一个整数：\n");
    scanf("%d",&num);
    for (int i=num;i>0;i--){
        sum*=i;
    }
    printf("%ld\n",sum);
    return 0;
}
