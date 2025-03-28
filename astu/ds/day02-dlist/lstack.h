/*************************************************************************
        > File Name: lstack.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月07日 星期五 18时41分15秒
 ************************************************************************/

#ifndef _LSTACK_H
#define _LSTACK_H

#include "dlist.h"

typedef dlist_t lstack_t;

extern int lstack_init(lstack_t **s, int size);

extern int lstack_empty(const lstack_t *s);

extern int lstack_push(lstack_t *s, const void *data);

extern int lstack_pop(lstack_t *s, void *data);

extern void lstack_destroy(lstack_t **s);

#endif










