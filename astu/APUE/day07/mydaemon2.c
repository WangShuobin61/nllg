/*************************************************************************
        > File Name: mydaemon2.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月11日 星期二 20时00分29秒
 ************************************************************************/

#include <stdio.h>
#include <syslog.h>
#include <errno.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/file.h>  // 包含flock函数所需的头文件

#define FLNAME	"/etc/out"
#define BUFSIZE	128
#define LOCK_FILE "/tmp/06mydaemon.lock"  // 定义锁文件路径

int mydaemon(void);

int main(void)
{
	FILE *fp = NULL;
	time_t tm;
	struct tm *tmp = NULL;
	char buf[BUFSIZE] = {0};
    int lock_fd;

	openlog("06mydaemon", LOG_PID, LOG_DAEMON);

	if (-1 == mydaemon()) {
		syslog(LOG_ERR, "mydaemon() error");
		exit(1);
	}

    // 单例检查：尝试获取文件锁
    lock_fd = open(LOCK_FILE, O_RDWR | O_CREAT, 0644);
    if (lock_fd == -1) {
        syslog(LOG_ERR, "open() lock file: %s", strerror(errno));
        exit(1);
    }
    if (flock(lock_fd, LOCK_EX | LOCK_NB) == -1) {
        syslog(LOG_ERR, "Another instance is already running");
        close(lock_fd);
        exit(1);
    }

	fp = fopen(FLNAME, "w");
	if (NULL == fp) {
		syslog(LOG_ERR, "fopen():%s", strerror(errno));
		exit(1);
	}

	while (1) {
		time(&tm);	
		tmp = localtime(&tm);
		if (NULL == tmp)
			break;
		memset(buf, '\0', BUFSIZE);
		strftime(buf, BUFSIZE, "%y/%m/%d %H:%M:%S\n", tmp);
		rewind(fp);
		fputs(buf, fp);
		printf("%s", buf);
		fflush(NULL);
		sleep(1);
	}

    // 注意：正常情况下，守护进程不会退出，所以以下代码可能不会执行
    close(lock_fd);  // 关闭锁文件描述符（可选）
	return 0;
}

int mydaemon(void)
{
	pid_t pid;
	int fd;

	umask(0);

	pid = fork();
	if (-1 == pid) {
		syslog(LOG_ERR, "fork():%s", strerror(errno));
		return -1;
	}
	if (pid > 0) {
		_exit(0);
	}

	if (-1 == setsid()) {
		syslog(LOG_ERR, "setsid():%s", strerror(errno));
		return -1;
	}
	chdir("/");

	fd = open("/dev/null", O_RDWR);
	if (-1 == fd) {
		syslog(LOG_ERR, "open():%s", strerror(errno));
		return -1;
	}
	dup2(fd, 0);
	dup2(fd, 1);
	dup2(fd, 2);

	return 0;
}

