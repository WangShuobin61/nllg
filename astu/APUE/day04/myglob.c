#include <stdio.h>
#include <glob.h>

#define BUFSIZE 1024

int main(int argc, char *argv[])
{
    glob_t res;
    int i;

    if (glob("/etc/a*", 0, NULL, &res)){
        fprintf(stderr, "glob() error\n");
        return 1;
    }
    for (i = 0; i < res.gl_pathc; i++){
        printf("%s\n", (res.gl_pathv)[i]);
    }
    globfree(&res);

    return 0;
}