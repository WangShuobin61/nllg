/* ************************************
        > 文件名: 02template.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-04-08
        > 创建时间: 09:54:30
 *********************************** */

#include <iostream>
using std::cin;
using std::cout;
using std::endl;
//using namespace std;

template <class T> T max(T a, T b , T c);

int main() {
    int a = 10;
    int b = 20;
    int c = 30;
    double d = 10.5;
    double e = 20.5;
    double f = 30.5;
    cout << max(a, b, c) << endl;
    cout << max(d, e, f) << endl;
    return 0;
}
template <class T>
T max(T a, T b, T c) {
    return (a > b)? ((a > c)? a : c) : ((b > c)? b : c);
}