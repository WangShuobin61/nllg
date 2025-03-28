/*************************************************************************
        > File Name: tea.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月12日 星期三 11时30分28秒
 ************************************************************************/

#include <stdio.h>
#include <signal.h>
#include <unistd.h>

static void handler1(int s);
int main(void)
{
	int i;

	signal(SIGINT, handler1);

	i = 0;
	while (1) {
		write(1, "*", 1);
		sleep(1);
		i ++;
		if (i >= 10 && i < 20)
			signal(SIGINT, SIG_DFL);
		else if (i >= 20)
			signal(SIGINT, SIG_IGN);
	}

	return 0;
}

static void handler1(int s)
{
	write(1, "!", 1);
}




