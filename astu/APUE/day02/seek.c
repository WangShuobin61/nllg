/*************************************************************************
        > File Name: seek.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月04日 星期二 10时09分10秒
 ************************************************************************/

#include <stdio.h>
#include <string.h>

#define BUFSIZE 64

int main(int argc, char **argv)
{
    FILE *fp = NULL;
    char buf[BUFSIZE] = {0};

    if(argc < 2)
        return 1;

    fp = fopen(argv[1],"r");
    if(NULL == fp)
        return 1;

    fseek(fp,10,SEEK_SET);
    printf("当前文件流指针位置%ld\n",ftell(fp));
    fread(buf,1,10,fp);
    printf("当前文件流指针位置%ld\n",ftell(fp));
    puts(buf);

    fclose(fp);

    return 0;
}
