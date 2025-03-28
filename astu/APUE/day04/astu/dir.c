/*************************************************************************
        > File Name: dir.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月06日 星期四 21时53分09秒
 ************************************************************************/

#include <stdio.h>
#include <dirent.h>

int main(void)
{
    DIR *dir == NULL;
    struct dirent *sp == NULL;
    
    dir = opendir(".");
    if(dir == NULL){
        perror("opendir函数错误，没有获取到目录流指针");
        return 1;
    }
    while((sp = readdir(dir) != NULL)){
        printf("%s\n",sp->d_name);
    }
    closedir(dir);

    return 0;
}
