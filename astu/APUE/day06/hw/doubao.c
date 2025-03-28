/*************************************************************************
        > File Name: doubao.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月10日 星期一 19时01分46秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_ARGS 100
#define MAX_LINE_LENGTH 1024

// 分割字符串为参数数组
void split_line(char *line, char **args) {
    char *token;
    int i = 0;

    token = strtok(line, " \t\n");
    while (token != NULL && i < MAX_ARGS - 1) {
        args[i++] = token;
        token = strtok(NULL, " \t\n");
    }
    args[i] = NULL;
}

// 执行命令
void execute_command(char **args) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid < 0) {
        perror("fork");
    } else if (pid == 0) {
        // 子进程
        if (execvp(args[0], args) == -1) {
            perror("execvp");
        }
        exit(EXIT_FAILURE);
    } else {
        // 父进程
        do {
            waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *args[MAX_ARGS];

    while (1) {
        printf("$ ");  // 显示命令提示符
        if (fgets(line, MAX_LINE_LENGTH, stdin) == NULL) {
            continue;
        }

        // 分割命令行输入
        split_line(line, args);

        if (args[0] == NULL) {
            continue;  // 空命令，继续下一次循环
        }

        if (strcmp(args[0], "exit") == 0) {
            break;  // 输入 exit 命令，退出 shell
        }

        // 执行命令
        execute_command(args);
    }

    return 0;
}

