/* ************************************
        > 文件名: fun.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-03-31
        > 创建时间: 11:45:31
 *********************************** */

#include <iostream>
using std::cin;
using std::cout;
using std::endl;
using namespace std;


//函数可以在 c++ 中重载
int add(int a, int b)
{
    return a + b;
}
double add(double a, double b)
{
    return a + b;
}
int main(){
    int a = 1;
    int b = 2;
    cout << add(a, b) << endl;
    double c = 1.1;
    double d = 2.2;
    cout << add(c, d) << endl;
    return 0;
}























