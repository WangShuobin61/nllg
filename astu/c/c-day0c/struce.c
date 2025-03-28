/*************************************************************************
        > File Name: struct.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月16日 星期四 11时39分43秒
 ************************************************************************/
#include <string.h>
#include <stdio.h>
#define NAMESIZE 32
struct stu_st{
    int id;
    char name[NAMESIZE];
    float score;
}
int main(void)
{
    struct stu_st s1;
    struct stu_st *p1;
    struct stu_st arr[3];
    int i;

    s1.id;
    strcpy(s1.name,"是新潮");
    s1.score = 100;

    p1 = &s1;
    printf("%d %s %f\n",p1->id,p1->name,p1->score);
    
    for(i = 0;i<3;i++){
        arr[i].id = i + 1;
        snprintf((arr+i)->name,NAMESIZE,"stu%d",i+1);
        arr[i].score = 100 - i; 
    }
    p1 = arr;
    for(i=0;i<3;i++){
        printf("%d %s %f\n",p1->id,p1->name,p1->score);
        p1++;
    }
    return 0;
}
