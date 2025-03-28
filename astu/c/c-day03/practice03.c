/*************************************************************************
        > File Name: practice03.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月04日 星期六 10时44分55秒
 ************************************************************************/

#include <stdio.h>
int main(){
    int number=0,big=0,small=0;
    char val;
    printf("请输入一些字符：");
    while(1){
    scanf("%c",&val);
    if(val =='\n') break;
    if(val >= 'A'&& val <='Z') big++;
    if(val >='a'&& val <='z') small++;
    if(val >='0'&& val <='9') number++;}
    printf("小写：%d，大写：%d，数字：%d\n",small,big,number);
    return 0;
}
