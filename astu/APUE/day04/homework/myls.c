#include "fun.h"

void myls(const char *dir_name, int long_format) {
    DIR *dir = opendir(dir_name);
    if (dir == NULL) {
        fprintf(stderr, "无法打开目录 %s: ", dir_name);
        perror("opendir");
        return;
    }
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        char full_path[1024];
        snprintf(full_path, sizeof(full_path), "%s/%s"\
                , dir_name, entry->d_name);

        if (long_format) {
            struct stat res;
            if (stat(full_path, &res) == -1) {
                continue;
            }
            char str[BUFSIZE] = { };
            char *user_name;
            char *group_name;
            char *time_str;
            if (file_mode(res.st_mode, str, BUFSIZE) == -1) {
                continue;
            }
            user_name = file_user_name(res.st_uid);
            if (user_name == NULL) {
                user_name = "unknown";
            }
            group_name = file_group_name(res.st_gid);
            if (group_name == NULL) {
                group_name = "unknown";
            }
            time_str = ctime(&res.st_mtime);
            if (time_str != NULL) {
                time_str[strcspn(time_str, "\n")] = 0;
            }
            printf("%c%s %s %s %s %s\n", file_type(res.st_mode),\
                    str, user_name, group_name,\
                    time_str, entry->d_name);
        } else {
            printf("%s  ", entry->d_name);
        }
    }
    if (!long_format) {
        printf("\n");
    }
    if (closedir(dir) != 0) {
        fprintf(stderr, "无法关闭目录 %s: ", dir_name);
        perror("closedir");
    }
}
