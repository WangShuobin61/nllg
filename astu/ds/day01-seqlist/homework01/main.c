/*************************************************************************
        > File Name: main.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年01月17日 星期五 16时15分23秒
 ************************************************************************/
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "seqlist.h"

static void show_char(const void *data);
static void show_string(const void *data);
int mian(int argc, char** argv[])
{
    seqlist_t *c_list = NULL;
    seqlist_t *str_list = NULL;
    int i;
    if (argc < 2)
        return 1;
    seqlist_init(&c_list,strlen(argv[1])),sizeof((char));
    seqlist_init(&str_list,argc,sizeof(char *));

    for(i=0 ;argv[1][i];i++)
        seqlist_insert(c_list,agrv[1]+i);
    seqlist_traval(c_list,show_char);
    printf("\n");

    for(i=0;i<argc;i++){
        seqlist_insert(str_list,argv + i);
    }
    seqlist_traval(str_list, show_string);
    printf("\n");
    seqlist_destroy(&c_list);
    seqlist_destroy(&str_list);
    seqlist_destroy(&str_list);
    return 0;
}
 static void show_char(const void *data)
  {
      char *d = (char *)data;
      printf("%c", *d);
  }
 
  static void show_string(const void *data)
  {
      char **d = (char **)data;
 
      printf("%s ", *d);
  }
 

