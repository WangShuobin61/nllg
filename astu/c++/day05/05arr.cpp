/* ************************************
        > 文件名: 05arr.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-04-08
        > 创建时间: 14:38:56
 *********************************** */

#include <iostream>
#include <cstring>
using std::cin;
using std::cout;
using std::endl;
//using namespace std;

template <typename T> class Array {
    public:
        Array(int s = 0);//构造函数
        Array(const Array& a);//拷贝构造函数
        ~Array();//析构函数
        T& operator[](int i);//重载[]运算符 非const版本
        const T& operator[](int i) const;//重载[]运算符 const版本
        Array& operator=(const Array& a);//重载=运算符
        void push_back(T value);
        template <typename T2> friend std::ostream& operator<<(std::ostream& os, const Array<T2>& a);//重载<<运算符
    private:
        T* m_p;//指向数组的指针
        int m_size;//数组的大小
};

template <typename T>
Array<T>::Array(int s):m_size(s){
    if (m_size > 0) {
        m_p = new T[m_size];
    }
    else {
        m_p = NULL;
    }
}
template <typename T>
Array<T>::Array(const Array& a){
    if (a.m_size > 0) {
        m_p = new T[a.m_size];
        m_size = a.m_size;
        memcpy(m_p, a.m_p, m_size * sizeof(T));
    }
    else {
        m_p = NULL;
        m_size = 0;
    }
}
template <typename T>
Array<T>::~Array(){
    if (m_p != NULL) {
        delete[] m_p;
        m_p = NULL;
        m_size = 0;
    }
}
template <typename T>
T& Array<T>::operator[](int i){
    return m_p[i];
}
template <typename T>
const T & Array<T>::operator[](int i) const{
    return m_p[i];
}
template <typename T>
Array<T> & Array<T>::operator=(const Array& a){
    if (this == &a) {
        return *this;
    }
    if (m_p != NULL) {
        delete[] m_p;
        m_p = NULL;
        m_size = 0;
    }
    if (a.m_size > 0) {
        m_p = new T[a.m_size];
        m_size = a.m_size;
        memcpy(m_p, a.m_p, m_size * sizeof(T));
    }
    return *this;
}

template <typename T>
void Array<T>::push_back(T value)
{
	T *tmp = NULL;
	tmp = new T[m_size + 1];
	memcpy(tmp, m_p, m_size * sizeof(T));
	delete[] m_p;
	m_p = tmp;
	m_p[m_size] = value;
	m_size++;
}

template <typename T> 
std::ostream& operator<<(std::ostream& out, const Array<T>& a){
    for (int i = 0; i < a.m_size; i++) {
        out << a.m_p[i] << " ";
    }
    out << std::endl;
    return out;
}


int main() {
	Array<int> a1(10);
	Array<int> a2; // 空的
	int i;

	for (i = 0; i < 10; i++)
		a1[i] = i + 1;

	cout << a1 << endl;

	a2 = a1;
	a2.push_back(100);
	a2.push_back(200);
	cout << a2 << endl;

    return 0;
}
