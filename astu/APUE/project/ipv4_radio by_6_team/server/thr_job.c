#include <sys/types.h>
#include <sys/socket.h>
#include <stdio.h>
#include "thr_job.h"
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include "main.h"
#include "mlib.h"
#include "tbf.h"
//#include "tbf_thr.h"
static int tbf_cnt;
//static int CNT;
void *sd_chn_list(void *list)
{
	struct chn_list_st *ls = (struct chn_list_st *)list;
	while(1){
		int totalsize = sizeof(struct chn_list_st);
		struct list_entry_st *prev_entry;
		for(int i = 0; i < chn_num; i++) {
			struct list_entry_st *entry;
			if(i == 0) {
				entry = (struct list_entry_st *)&ls->lists[0];
			}else {
				entry = (struct list_entry_st *)((char *)prev_entry \
						+ sizeof(struct list_entry_st) + prev_entry->len);
			}
			totalsize += sizeof(struct list_entry_st) + entry->len;
			prev_entry = entry;
		}

		ssize_t s_data = sendto(udp_socket, list, totalsize, \
				0, (struct sockaddr *)&raddr, sizeof(raddr));
		if(s_data == -1) {
			perror("sendto()");
		}
		printf("list sent!\n");
		sleep(1);
	}
}

void *sd_chn_data(void *data)
{
	struct chn_data_st chn;
	chn.chnid = *((int8_t *)data);
	int r_cnt, ret;
	long double sleep_time = 0;
	//tbf_t *tbf = tbf_init(MAX_DATA_MSG, MAX_DATA_MSG);
	char buf[MAX_DATA_MSG] = {};

	while(1){
	//	tbf_fetch_token(tbf, MAX_DATA_MSG);
		memset(buf, 0, MAX_DATA_MSG);
		r_cnt = mlib_read_chn_data(chn.chnid, buf, MAX_DATA_MSG);
		if(r_cnt == 0) {
			break;
		}else if(r_cnt == -1) {
			perror("read()");
			exit(1);
		}
		sleep_time =  (MAX_DATA_MSG - 1) * 8.0 * 1e6 / info[chn.chnid].bps;
		memcpy(chn.data, buf, r_cnt);
		ret = sendto(udp_socket, &chn, MAX_DATA_MSG + 1, 0, (struct sockaddr *)&raddr, sizeof(raddr));
		printf("chnid：%d  send:%dbyte \n", chn.chnid, ret);
		usleep((long long)sleep_time - 1);
	//	if (r_cnt <	MAX_DATA_MSG) {
	//		tbf_return_token(tbf, MAX_DATA_MSG - r_cnt);
	//	sleep(1);
		
	}

//	tbf_destroy(tbf);
	return NULL;
}
