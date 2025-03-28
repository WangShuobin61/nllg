/*************************************************************************
        > File Name: myshell.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月10日 星期一 19时02分56秒
 ************************************************************************/

#ifndef _MYSHELL_H
#define _MYSHELL_H

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 100
#define MAX_LINE_LENGTH 1024

extern void split_line(char *line, char **args);

extern void execute_command(char **args);

#endif
