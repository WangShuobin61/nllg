/*************************************************************************
        > File Name: mydaemon.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月11日 星期二 16时26分24秒
 ************************************************************************/
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/file.h>
#include <signal.h>

#define FLNAME "/tmp/out"
#define LOCKFILE "/tmp/mydaemon.lock"
#define BUFSIZE 128

int mydaemon(void);
int is_single_instance(void);
pid_t get_running_pid();
void cleanup(int signum);

int main(void)
{
    FILE *fp = NULL;
    time_t tm;
    struct tm *tmp = NULL;
    char buf[BUFSIZE] = {0};

    // 注册信号处理函数
    signal(SIGTERM, cleanup);
    signal(SIGINT, cleanup);

    // 首先创建守护进程
    if (-1 == mydaemon()) {
        fprintf(stderr, "mydaemon() 函数调用出错\n");
        exit(1);
    }

    // 在守护进程中检查单例
    if (!is_single_instance()) {
        fprintf(stderr, "守护进程的另一个实例已经在运行\
                ，进程号为 %d。\n", get_running_pid());
        exit(1);
    }

    fp = fopen(FLNAME, "w");
    if (NULL == fp) {
        perror("fopen()");
        exit(1);
    }

    while (1) {
        time(&tm);
        tmp = localtime(&tm);
        if (NULL == tmp)
            break;
        memset(buf, '\0', BUFSIZE);
        strftime(buf, BUFSIZE, "%Y/%m/%d %H:%M:%S\n", tmp);
        rewind(fp);
        fputs(buf, fp);
        fflush(fp);
        sleep(1);
    }
    fclose(fp);
    // 正常退出时清理锁文件
    cleanup(0);
    return 0;
}

int mydaemon(void)
{
    pid_t pid;
    int fd;

    umask(0);
    pid = fork();
    if (-1 == pid) {
        perror("fork()");
        return -1;
    }
    if (pid > 0) {
        _exit(0);
    }
    if (-1 == setsid()) {
        perror("setsid()");
        return -1;
    }
    chdir("/");
    fd = open("/dev/null", O_RDWR);
    if (-1 == fd) {
        perror("open()");
        return -1;
    }
    dup2(fd, 0);
    dup2(fd, 1);
    dup2(fd, 2);
    return 0;
}

int is_single_instance(void)
{
    int fd = open(LOCKFILE, O_WRONLY \
            | O_CREAT | O_TRUNC, 0644); 
    if (fd < 0) {
        perror("open");
        return 0;
    }

    struct flock lock;
    lock.l_type = F_WRLCK;  // 写锁
    lock.l_start = 0;
    lock.l_whence = SEEK_SET;
    lock.l_len = 0;

    if (fcntl(fd, F_SETLK, &lock) < 0) {
        close(fd);
        return 0;
    }

    char pid_str[20];
    snprintf(pid_str, sizeof(pid_str), "%d\n", getpid());
    if (write(fd, pid_str, strlen(pid_str)) < 0) {
        perror("write");
        close(fd);
        return 0;
    }

    // 注意：此处不关闭fd，保持文件描述符打开以维持锁
    return 1;
}

pid_t get_running_pid() {
    int fd = open(LOCKFILE, O_RDONLY);
    if (fd < 0) {
        perror("open lock file");
        return -1;
    }
    char pid_str[20];
    ssize_t n = read(fd, pid_str, sizeof(pid_str) - 1);
    if (n > 0) {
        pid_str[n] = '\0';
        pid_t pid = atoi(pid_str);
        close(fd);
        return pid;
    } else if (n == 0) {
        fprintf(stderr, "Lock file is empty.\n");
    } else {
        perror("read lock file");
    }
    close(fd);
    return -1;
}

void cleanup(int signum) {
    // 删除锁文件
    unlink(LOCKFILE);
    if (signum != 0) {
        exit(0);
    }
}
