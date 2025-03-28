/*************************************************************************
        > File Name: tree.h
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年02月11日 星期二 09时27分30秒
 ************************************************************************/

#ifndef _TREE_H
#define _TREE_H

struct node {
    void *data;
    struct node *left;
    struct node *right;
};

typedef struct tree{
    int size;
    struct node *root; 
}tree_t;

typedef int(*cmp_t)(const void *data, const void *key);

typedef void(*pri_t)(const void *data);

int tree_init(tree_t **mytree, int size);

int tree_insert(tree_t *mytree, const void *data, cmp_t cmp);

int tree_delete(tree_t *mytree, const void *key, cmp_t cmp);

void *tree_find(const tree_t *mytree, const void *data, cmp_t cmp);

void tree_traval(const tree_t *mytree, pri_t pri);

void tree_destroy(tree_t **mytree);

#endif
