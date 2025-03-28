/*
#include "mlib.h"
#include "../include/proto.h"
#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	struct chn_list_st *list;
	int number, i;
	mlib_get_chn_list(&list, &number);
	int len;
//	for(i = 0;i < number;i++)
//	{
//		printf("频道号：%d", list->lists[i].chnid);
//		len = list->lists[i].len;
//		printf(" 描述长度：%d\n", len);
//		printf("描述：%s\n", list->lists[i].descr);
//	}
	struct list_entry_st *prev_entry;
	for (int i = 0; i < number; i++) {
		// 手动计算每个条目的地址
		struct list_entry_st *entry;
		if (i == 0) {
			entry = (struct list_entry_st *)(list->lists);
		} else {
			// 上一个条目地址 + 上一个条目大小
			entry = (struct list_entry_st *)((char *)prev_entry + sizeof(struct list_entry_st) + prev_entry->len);
		}
		printf("频道号：%d 描述长度：%d\n", entry->chnid, entry->len);
		printf("描述：%s\n", entry->descr);
		prev_entry = entry;
	}

	mlib_read_chn_data(1, NULL, 0);
	get_chn_info();
	free(list);	
	return 0;
}
*/
