#include "fun.h"
char file_type(mode_t mode)
{
    char res;
    switch (mode & S_IFMT) {
        case S_IFREG:   res = '-';
            break;
        case S_IFDIR:   res = 'd';
            break;
        default:    res = '?';
            break;
    }
    return res;
}
int file_mode(mode_t mode, char *buf, int size)
{
    int mode_value[] = {
        S_IRUSR, S_IWUSR, S_IXUSR, S_IRGRP,\
            S_IWGRP, S_IXGRP, S_IROTH,\
            S_IWOTH, S_IXOTH
    };
    int i;
    if (size < 10)
        return -1;
    strcpy(buf, "rwxrwxrwx");

    for (i = 0; i < 9; i++) {
        if (!(mode & mode_value[i]))
            buf[i] = '-';
    }
    return 0;
}
char *file_user_name(uid_t uid)
{
    struct passwd *pw = getpwuid(uid);
    if (pw == NULL)
        return NULL;
    return pw->pw_name;
}

char *file_group_name(gid_t gid)
{
    struct group *gr = getgrgid(gid);
    if (gr == NULL)
        return NULL;
    return gr->gr_name;
}
