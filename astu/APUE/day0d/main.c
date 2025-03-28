/* ************************************
        > 文件名: main.c
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-19
        > 创建时间: 16:44:29
 *********************************** */

#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#include "tbf.h"

#define BUFSIZE	32
#define CPS		10	 // 速率
#define BURST	((CPS) * 10) // 上限
#define CNT		10

int mycpy_sysio(int rfd, int wfd);
int main(int argc, char *argv[])
{
	int fd1;

	if (argc < 2)
		return 1;

	fd1 = open(argv[1], O_RDONLY);
	if (-1 == fd1) {
		printf("errno:%d, err_string:%s\n", errno, strerror(errno));
		perror("open()函数调用失败");
		return 1;
	}

	mycpy_sysio(fd1, 1);

	close(fd1);
	
	return 0;
}

int mycpy_sysio(int rfd, int wfd)
{
	char buf[BUFSIZE] = {0};
	int cnt;
	int td;
	td = tbf_init(CPS, BURST);
	while (1) {
		tbf_fetch_token(td, CNT);
		memset(buf, 0, BUFSIZE);
		cnt = read(rfd, buf, CNT);
		if (0 == cnt)
			break;
		else if (-1 == cnt) {
			perror("失败函数是read()");
			return -1;
		}
		write(wfd, buf, cnt);	
		if (cnt < CNT) {
			tbf_return_token(td, CNT - cnt);
		}
	}
	tbf_destroy(td);
	return 0;
}

