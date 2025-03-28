        #define _GNU_SOURCE
        #include <stdio.h>
        #include <sys/types.h>
        #include <sys/stat.h>  // 包含标准POSIX头文件
        #include <unistd.h>
        #include <string.h>
        #include <pwd.h>
        #include <grp.h>
        
        #define BUFSIZE 16
        
        // 函数声明
        char file_type(mode_t mode);
        int file_mode(mode_t mode, char *buf, int size);
        char *file_user_name(uid_t uid);
        char *file_group_name(gid_t gid);
        
        int main(int argc, char **argv)
        {
            struct stat res;
            char str[BUFSIZE] = { };
            char *user_name;
            char *group_name;
        
            // 检查命令行参数数量
            if (argc < 2)
                return 1;
        
            // 获取文件状态信息
            if (-1 == stat(argv[1], &res)) {
                perror("stat()");
                return 1;
            }
        
            // 获取文件权限信息
            if (file_mode(res.st_mode, str, BUFSIZE) == -1) {
                fprintf(stderr, "Buffer size is too small.\n");
                return 1;
            }
        
            // 获取文件所有者用户名
            user_name = file_user_name(res.st_uid);
            if (user_name == NULL) {
                user_name = "unknown";
            }
        
            // 获取文件所属组名
            group_name = file_group_name(res.st_gid);
            if (group_name == NULL) {
                group_name = "unknown";
            }
        
            // 输出文件信息，包含文件类型、权限、所有者、所属组和文件名
            printf("%c%s %s %s %s\n", file_type(res.st_mode), str, user_name, group_name, argv[1]);
        
            return 0;
        }
        
        // 根据文件模式返回文件类型字符
        char file_type(mode_t mode)
        {
            char res;
            switch (mode & S_IFMT) {
                case S_IFREG:
                    res = '-';
                    break;
                case S_IFDIR:
                    res = 'd';
                    break;
                default:
                    res = '?';
                    break;
            }
            return res;
        }
        
        // 将文件权限信息存储到缓冲区
        int file_mode(mode_t mode, char *buf, int size)
        {
            int mode_value[] = {
                S_IRUSR, S_IWUSR, S_IXUSR, S_IRGRP, S_IWGRP, S_IXGRP, S_IROTH, S_IWOTH, S_IXOTH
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
        
        // 根据用户ID返回用户名
        char *file_user_name(uid_t uid)
        {
            struct passwd *pw = getpwuid(uid);
            if (pw == NULL)
                return NULL;
            return pw->pw_name;
        }
        
        // 根据组ID返回组名
        char *file_group_name(gid_t gid)
        {
            struct group *gr = getgrgid(gid);  // 修正拼写错误
            if (gr == NULL)
                return NULL;
            return gr->gr_name;
        }