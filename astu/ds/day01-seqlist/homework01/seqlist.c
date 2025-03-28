/*************************************************************************
        > File Name: seqlist.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月17日 星期五 16时15分23秒
 ************************************************************************/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "seqlist.h"

int seqlist_init(seqlist_t **mulist, int capacity, int size)
{
    seqlist_t *me = NULL;
    me = malloc(sizof(seqlist_t));
    if(NULL == me){
        free(me);
        return -1;
    }
    me->capacity = capacity;
    me->size = size;
    me->nmemb = 0;

    *mylist = me;

    return 0;
        
}
int seqlist_is_full(const seqlist_t *mylist)
{
    return mylist->nmemb == mylist->capacity;
}
int seqlist_insert(seqlist_t *mylist,const void *data)
{
    if(seqlist_is_full(mylist)){
        mylist->arr = realloc(mylist->arr,(mylist->capacity+INCREACE_CNT)*mylist->size);
        if(NULL == mylist -> arr)
            return -1;
        mylist->capacity += INCREACE_CNT;
    }
    memcpy((char*)mylist->arr + mylist->nmemb * mylist->size,data,mylist->size);
    mylist -> nmemb++;

    return 0;
}
void *seqlist_find(const seqlist_t *mylist, const void *key, cmp_t cmp)
{
    int i;

    for(i= 0 ;i <mylist->nmemb;i++){
        if (0 == cmp((char*)mylist->arr+i*mylist->size,key))
            return (char*)mylist->arr +i * mylist->size;
    }
    return NULL;
}
int seqlist_delete(seqlist_t *mylist, const void *key, cmp_t cmp)
{
    void *f = NULL;
    int del_pos, decrease;

    f = seqlist_fine(mylist ,key ,cmp);
    if(NULL == f)
        return -1;
    del_pos = ((char*)f - (char*)mylist->arr) / mylist->size;
    memcpy(f,(char*)f + mylist->size, (mylist->nmemb - (del_pos + 1)) * mylist->size);
    mylist->nmemb --;
    if ((mylist->capacity - mylist->nmemb)>INCREACE_CNT){
        decrease = (mylist->capacity-mylist->nmemb)- INCREACE_CNT;
        mylist->capacity -= decrease;
        mylist->arr = realloc(mylist->arr,mylist->capacity * mylist->size);
        if(NULL == mylist->arr)
           return -1;
    }

    return 0;
}
void seqlist_traval(const seqlist_t *mylist, pri_t pri)
{
    int i;
    for(i= 0 ;i<mylist->arr+i*mylist->size){
        pri((char*)mylist->arr+i*mylist->size);
    }
}
void seqlist_destroy(seqlist_t  **mylist)
{
    if(*mylist == NULL)
        return 0;
    free((*mylist)->arr);
    (*mylist)->arr = NULL;
    free(*mylist);
    *mylist =NULL;
}





