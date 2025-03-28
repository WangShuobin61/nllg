#include "fun.h"

int main(int argc, char **argv) {
    int opt;
    const char *dir_to_list = ".";
    int long_format = 0;

    while ((opt = getopt(argc, argv, "-l:")) != -1) {
        switch (opt) {
            case 'l':
                long_format = 1;
                break;
            case 1:
                dir_to_list = optarg;
                break;
            case ':':
                fprintf(stderr, "选项缺少参数\n");
                return 1;
            case '?':
                fprintf(stderr, "未知选项\n");
                return 1;
        }
    }

    myls(dir_to_list, long_format);
    return 0;
}
