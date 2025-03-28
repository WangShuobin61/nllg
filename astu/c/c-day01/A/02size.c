/*************************************************************************
        > File Name: 02size.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月02日 星期四 18时43分26秒
 ************************************************************************/

#include <stdio.h>
int main(void)
{
    printf("char所占的存储空间大小为：%ldByte\n",sizeof(char));
    printf("short所占的存储空间大小为：%ldByte\n",sizeof(short));
    printf("int所占的存储空间大小为：%ldByte\n",sizeof(int));
    printf("long所占的存储空间大小为：%ldByte\n",sizeof(long));
    printf("long long所占的存储空间大小为：%ldByte\n",sizeof(long long));
    printf("float所占的存储空间大小为：%ldByte\n",sizeof(float));
    printf("double所占的存储空间大小为：%ldByte\n",sizeof(double));
    printf("double所占的存储空间大小为：%ldByte\n",sizeof(long double));
    return 0;
}
