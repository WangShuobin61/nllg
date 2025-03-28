/*************************************************************************
  > File Name: cache.c
  > Author: 逆旅流光
  > Mail: wang2206419334@foxmail.com
  > Created Time: 2025年03月04日 星期二 11时21分54秒
 ************************************************************************/

#include <stdio.h>
#include <unistd.h>

int main(void)
{
    while(1){
        printf("我叫史新超");
        sleep(1);
        fflush(NULL);//强制刷新
    }
    return 0;
}
