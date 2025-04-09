/* ************************************
        > 文件名: template.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-04-08
        > 创建时间: 09:24:34
 *********************************** */

//模板

#include <iostream>
using std::cin;
using std::cout;
using std::endl;
//using namespace std;

template <typename T> T max(T a, T b);
template <typename T> void swap2num(T *a, T *b);

int main() {
    int a = 10, b = 20;
    double c = 10.5, d = 20.5;
    cout << max(a, b) << endl;
    cout << max(c, d) << endl;
    swap2num(&a, &b);
    cout << a << " " << b << endl;
    swap2num(&c, &d);
    cout << c << " " << d << endl;

    return 0;
}

//函数模板
template <typename T>
T max(T a, T b) {
    return (a > b) ? a : b;
}

template <typename T>
void swap2num(T *a, T *b) {
    T temp = *a;
    *a = *b;
    *b = temp;
}
