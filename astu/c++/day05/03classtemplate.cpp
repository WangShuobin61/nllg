/* ************************************
        > 文件名: 03classtemplate.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-04-08
        > 创建时间: 10:24:21
 *********************************** */

#include <iostream>
using std::cin;
using std::cout;
using std::endl;
//using namespace std;

//点类模板
template <typename T1, typename T2>
class Point {
    private:
        T1 x;
        T2 y;
    public:
        Point(T1 x, T2 y) {
            this->x = x;
            this->y = y;
        }
        void show(){
            cout << "x = " << x << ", y = " << y << endl;
        };
};
int main() {
    Point<int,int> p1(1, 2);
    p1.show();
    Point<double,double> p2(1.1, 2.2);
    p2.show();
    return 0;
}
