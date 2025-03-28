/*************************************************************************
        > File Name: myshell.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月10日 星期一 19时02分06秒
 ************************************************************************/

#include <stdio.h>
#include "myshell.h"

void split_line(char *line, char **args){
    char *token;
    int i = 0;

    token = strtok(line," \t\n");
    while (token != NULL && i < MAX_ARGS - 1){
        args[i++] = token;
        token = strtok(NULL," \t\n");
    }
    args[i] = NULL;
}

void execute_command(char **args){
    pid_t pid;
    int status;

    pid = fork();
    if(pid < 0)
        perror("fork()");
    else if(0 == pid){
        if(execvp(args[0],args)==-1){
            perror("execvp");
        }
        exit(EXIT_FAILURE);
    }else{
        do{
            waitpid(pid,&status,WUNTRACED);
        }while(!WIFEXITED(status)&&!WIFSIGNALED(status));
    }
}

