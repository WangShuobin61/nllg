/*************************************************************************
        > File Name: io.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月04日 星期二 15时24分16秒
 ************************************************************************/
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define BUFSIZE	32

int mycpy_sysio(int rfd, int wfd);
int main(int argc, char *argv[])
{
	int fd1, fd2;

	if (argc < 3)
		return 1;

	fd1 = open(argv[1], O_RDONLY);
	if (-1 == fd1) {
		// 打印失败的原因
        printf("erron:%d,err_string:%s\n",errno,strerror(errno));
        perror("open函数调用失败");
        return 1;
	}
	fd2 = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0666);
	if (-1 == fd2) {
		close(fd1);
		return 1;
	}

	mycpy_sysio(fd1, fd2);

	close(fd1);
	close(fd2);

	return 0;
}

int mycpy_sysio(int rfd, int wfd)
{
	char buf[BUFSIZE] = {0};
	int cnt;

	while (1) {
		memset(buf, 0, BUFSIZE);
		cnt = read(rfd, buf, BUFSIZE);
		if (0 == cnt)
			break;
		else if (-1 == cnt) {
			return -1;
		}
		write(wfd, buf, cnt);
	}

	return 0;
}

