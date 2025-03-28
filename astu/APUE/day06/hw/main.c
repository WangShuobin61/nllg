/*************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月10日 星期一 19时02分56秒
 ************************************************************************/

#include <stdio.h>
#include "myshell.h"

int main(void){
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];

    while(1){
        printf("$ ");
        if(fgets(line, MAX_LINE_LENGTH, stdin) == NULL){
            continue;
        }

        split_line(line, args);

        if(args[0] == NULL){
            continue;
        }

        if(strcmp(args[0], "exit") == 0){
            break;
        }
        execute_command(args);
    }
    return 0;
}
