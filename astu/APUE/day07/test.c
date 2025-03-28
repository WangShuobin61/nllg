/*************************************************************************
        > File Name: test.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月11日 星期二 11时47分07秒
 ************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>  // 包含 getpid、getppid、getpgrp、getsid 等函数的头文件

int main(void) {
    pid_t pid;

    // 打印父进程的信息
    printf("我是父进程 pid：%d，ppid：%d，gid：%d，sid：%d\n",
           getpid(), getppid(), getpgrp(), getsid(0));

    pid = fork();
    if (-1 == pid) {
        perror("fork()");
        return 1;
    } else if (0 == pid) {
        // 创建一个新的进程组，子进程成为新进程组的组长
        setpgid(0, 0);
        // 打印子进程的信息
        printf("我是子进程 pid：%d，ppid：%d，gid：%d，sid：%d\n",
               getpid(), getppid(), getpgrp(), getsid(0));
        exit(0);
    }
    // 父进程等待子进程结束
    wait(NULL);

    return 0;
}
