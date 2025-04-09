/* ************************************
        > 文件名: thread.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-04-09
        > 创建时间: 11:42:43
 *********************************** */

#include <iostream>
using std::cin;
using std::cout;
using std::endl;
using namespace std;
#include <thread>

void func()
{
    cout << "线程1开始执行" << endl;
    cout << "线程1结束执行" << endl;
}
void func2(int a, int b)
{
    cout << "线程2开始执行" << endl;
    cout << "a = " << a << ", b = " << b << endl;
    cout << "线程2结束执行" << endl;
}
int main()
{
    std::thread t(func);
    t.join();//等待线程结束
    std::thread t2(func2, 1, 2);
    t2.join();//等待线程结束 和 wait() 类似
    //t2.detach();//分离线程，不等待线程结束，主线程结束，子线程也会结束，
    // 但是子线程的资源不会被释放，可能会导致程序崩溃，所以不建议使用 detach() 函数，建议使用 join() 函数
    cout << "主线程结束" << endl;
    return 0;
}

