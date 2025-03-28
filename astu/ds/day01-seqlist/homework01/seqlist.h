/*************************************************************************
        > File Name: seqlist.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月17日 星期五 16时15分23秒
 ************************************************************************/

#ifndef _SEQLIST_H
#define _SEQLIST_H
#define INCREACE_CNT    5
typedef struct {
    void *arr;
    int capacity;
    int nmemb;
    int size;
}
typedef int (*cmp_t)(const void *data, const void *key);
typedef void(*pri_t)(const void *data);

int seqlist_init(seqlist_t **mulist, int capacity, int size);
int seqlist_is_full(const seqlist_t *mylist);
int seqlist_insert(seqlist_t *mylist,const void *data);
void *seqlist_find(const seqlist_t *mylist, const void *key, cmp_t cmp);
int seqlist_delete(seqlist_t *mylist, const void *key, cmp_t cmp);
void seqlist_traval(const seqlist_t *mylist, pri_t pri);
void seqlist_destroy(seqlist_t  **mylist);
#endif

