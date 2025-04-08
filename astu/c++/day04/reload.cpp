/* ************************************
        > 文件名: reload.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-04-03
        > 创建时间: 09:46:01
 *********************************** */

#include <iostream>
using std::cin;
using std::cout;
using std::endl;
//using namespace std;

class Complex {
    public:
        Complex() : m_real(0.0), m_img(0.0) {}// 构造函数
        Complex(float real, float img) : m_real(real), m_img(img) {}// 构造函数
        void show() {cout << m_real << "+" << m_img << "i" << endl;}// 成员函数
        // 重载运算符
        Complex operator+(const Complex &c);// 成员函数
        Complex operator-(const Complex &c);// 成员函数
        //友元函数
        friend Complex operator*(const Complex &c1, const Complex &c2);// 友元函数
        friend Complex operator/(const Complex &c1, const Complex &c2);// 友元函数
        // += == !=
        friend Complex &operator+=(Complex &c1, const Complex &c2);// 友元函数
        friend bool operator==(const Complex &c1, const Complex &c2);// 友元函数
        friend bool operator!=(const Complex &c1, const Complex &c2);// 友元函数

    private:
        float m_real;
        float m_img;
};

Complex Complex::operator+(const Complex &c)
{
    Complex res;
    res.m_real = this->m_real + c.m_real;
    res.m_img = this->m_img + c.m_img;
    return res;
};
Complex Complex::operator-(const Complex &c)
{
    Complex res;
    res.m_real = this->m_real - c.m_real;
    res.m_img = this->m_img - c.m_img;
    return res;
};
// 友元函数
Complex operator*(const Complex &c1, const Complex &c2)
{
    Complex res;
    res.m_real = c1.m_real * c2.m_real - c1.m_img * c2.m_img;
    res.m_img = c1.m_real * c2.m_img + c1.m_img * c2.m_real;
    return res;
}
// 友元函数
Complex operator/(const Complex &c1, const Complex &c2)
{
    Complex res;
    res.m_real = (c1.m_real * c2.m_real + c1.m_img * c2.m_img) / (c2.m_real * c2.m_real + c2.m_img * c2.m_img);
    res.m_img = (c1.m_img * c2.m_real - c1.m_real * c2.m_img) / (c2.m_real * c2.m_real + c2.m_img * c2.m_img);
    return res;
}

Complex &operator+=(Complex &c1, const Complex &c2)
{
    c1.m_real += c2.m_real;
    c1.m_img += c2.m_img;
    return c1;
}
bool operator==(const Complex &c1, const Complex &c2)
{
    return c1.m_real == c2.m_real && c1.m_img == c2.m_img;
}
bool operator!=(const Complex &c1, const Complex &c2)
{
    return c1.m_real != c2.m_real || c1.m_img != c2.m_img;
}

int main(void)
{
    Complex c1(1.2, 7.2);
    Complex c2(2.3, 5.6);
    cout << "c1: ";
    c1.show();
    cout << "c2: ";
    c2.show();
    
    cout << "c1 + c2 = ";
    Complex c3 = c1 + c2;
    c3.show();
    cout << "c1 - c2 = ";
    Complex c4 = c1 - c2;
    c4.show();
    cout << "c1 * c2 = ";
    Complex c5 = c1 * c2;
    c5.show();
    cout << "c1 / c2 = ";
    Complex c6 = c1 / c2;
    c6.show();
    cout << "c1 += c2 = ";
    c1 += c2;
    c1.show();
    cout << "c1 == c2 : ";
    if(c1 == c2)
    {
        cout << "c1 == c2" << endl;
    }
    else
    {
        cout << "c1 != c2" << endl;
    }

    

    return 0;
}
