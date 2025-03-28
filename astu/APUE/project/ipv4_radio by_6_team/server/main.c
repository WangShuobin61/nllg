#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <stdio.h>
//#include "tbf.h"
#include "main.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <net/if.h>
#include <dirent.h>
#include "thr_pool.h"
#include "thr_job.h"
#include "mlib.h"
#include "../include/proto.h"

int udp_socket;
struct sockaddr_in raddr;
struct chn_list_st *lists;
int chn_num;
chnid_t chnid[CHN_NR];
int main(void)
{
	int td, i;
	int size;
	struct ip_mreqn imr;
	thrpool_t *tpool;
	task_t task;

	udp_socket = socket(AF_INET, SOCK_DGRAM, 0);
	if (-1 == udp_socket) {
		perror("socket()");
		exit(1);
	}

	inet_aton(GROUP_ADDR, &imr.imr_multiaddr);
	inet_aton("0.0.0.0", &imr.imr_address);
	imr.imr_ifindex = if_nametoindex("ens33");

	if (-1 == setsockopt(udp_socket, IPPROTO_IP, IP_MULTICAST_IF, &imr, sizeof(imr))) {
		perror("setsockopt()");
		goto ERROR;
	}

	raddr.sin_family = AF_INET;
	inet_aton(GROUP_ADDR, &raddr.sin_addr);
	raddr.sin_port = htons(GROUP_PORT);


	mlib_get_chn_list(&lists, &chn_num);
	if(get_chn_info() == -1)
	{
		fprintf(stderr, "get_chn_info failed\n");
		goto ERROR;
	}
	
	task.thr_task = sd_chn_list;
	task.arg = lists;
	task.next = NULL;
	thread_pool_init(&tpool, 6, 200);
	thread_pool_add_task(tpool, &task);
	for(i = 1;i <= chn_num;i++)
	{
		chnid[i] = (chnid_t)i;	
		task_t chn_task;
		chn_task.thr_task = sd_chn_data;
		chn_task.arg = &chnid[i];
		chn_task.next = NULL;
		thread_pool_add_task(tpool, &chn_task);
	}
	sleep(1);
    thread_pool_destroy(&tpool);

	close(udp_socket);

	return 0;
ERROR:
	close(udp_socket);
	exit(1);
}

