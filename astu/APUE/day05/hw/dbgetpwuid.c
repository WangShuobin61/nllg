/*************************************************************************
        > File Name: mygetpwuid.c
        > Author: 逆旅流光
        > Mail: wang2206419334@foxmail.com
        > Created Time: 2025年03月07日 星期五 19时06分31秒
 ************************************************************************/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>

// 定义 passwd 结构体
struct passwd {
    char *pw_name;  
    char *pw_passwd;    
    uid_t pw_uid;        
    gid_t pw_gid;        
    char *pw_gecos;      
    char *pw_dir;        
    char *pw_shell;      
};

// 自定义 mygetpwuid 函数
struct passwd *mygetpwuid(uid_t uid) {
    FILE *fp;
    char line[1024];
    struct passwd *pw = NULL;
    char *token;
    char *line_ptr;

    fp = fopen("/etc/passwd", "r");
    if (fp == NULL) {
        perror("fopen");
        return NULL;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        pw = (struct passwd *)malloc(sizeof(struct passwd));
        if (pw == NULL) {
            perror("malloc");
            fclose(fp);
            return NULL;
        }

        line_ptr = line; // 让 line_ptr 指向 line 数组
        token = strsep(&line_ptr, ":");
        pw->pw_name = strdup(token);

        token = strsep(&line_ptr, ":");
        pw->pw_passwd = strdup(token);

        token = strsep(&line_ptr, ":");
        pw->pw_uid = atoi(token);

        if (pw->pw_uid == uid) {
            token = strsep(&line_ptr, ":");
            pw->pw_gid = atoi(token);

            token = strsep(&line_ptr, ":");
            pw->pw_gecos = strdup(token);

            token = strsep(&line_ptr, ":");
            pw->pw_dir = strdup(token);

            token = strsep(&line_ptr, ":");
            if (token != NULL) {
                token[strcspn(token, "\n")] = 0;
                pw->pw_shell = strdup(token);
            } else {
                pw->pw_shell = strdup("");
            }

            fclose(fp);
            return pw;
        }
        free(pw->pw_name);
        free(pw->pw_passwd);
        free(pw);
        pw = NULL;
    }

    fclose(fp);
    return NULL;
}

int main() {
    uid_t uid = getuid();
    struct passwd *pw = mygetpwuid(uid);

    if (pw != NULL) {
        printf("Username: %s\n", pw->pw_name);
        printf("Password: %s\n", pw->pw_passwd);
        printf("UID: %u\n", pw->pw_uid);
        printf("GID: %u\n", pw->pw_gid);
        printf("Real Name: %s\n", pw->pw_gecos);
        printf("Home Directory: %s\n", pw->pw_dir);
        printf("Shell: %s\n", pw->pw_shell);

        free(pw->pw_name);
        free(pw->pw_passwd);
        free(pw->pw_gecos);
        free(pw->pw_dir);
        free(pw->pw_shell);
        free(pw);
    } else {
        printf("User not found.\n");
    }

    return 0;
}
i
