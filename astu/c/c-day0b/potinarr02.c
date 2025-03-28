#include <stdio.h>
#include <string.h>  // 包含 strlen 函数所需的头文件
#define N 2 
int main(int argc, char **argv)
{
    int i;
    // 输出命令行参数
    for (i = 0; i < argc; i++) {
        puts(argv[i]);
    }

    int num = 0;
    i = 0;
    while (argv[i]!= NULL) {
        int len = strlen(argv[i]);  // 获取当前字符串的长度
        int j = 0;
        int value = 0;
        int sign = 1;  // 用于处理正负号
        if (argv[i][0] == '-') {  // 处理负数
            sign = -1;
            j = 1;
        } else if (argv[i][0] == '+') {  // 处理正数，跳过符号
            j = 1;
        }
        for (; j < len; j++) {
            if (argv[i][j] >= '0' && argv[i][j] <= '9') {  // 检查字符是否为数字
                value = value * 10 + (argv[i][j] - '0');  // 将字符转换为数字并累加到 value 中
            } else {
                break;  // 一旦遇到非数字字符，停止转换
            }
        }
        num += sign * value;  // 根据符号累加值
        i++;
    }
    printf("%d\n", num);
    return 0;
}
