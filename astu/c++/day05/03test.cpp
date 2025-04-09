/* ************************************
        > 文件名: 03test.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-04-08
        > 创建时间: 11:23:12
 *********************************** */

#include <iostream>
using std::cin;
using std::cout;
using std::endl;
//using namespace std;

//目标：使用模板类和运算符重载实现一个类型通用的变长数组类，支持通过[]运算符访问修改成员，支持使用=运算符在对象间赋值。支持cout输出对象。
template <typename T>
class Array {
    private:
        T *arr;//指向数组的指针
        int size;//数组的大小
    public:
        Array(int size) {
            this->size = size;//初始化数组的大小
            arr = new T[size];//分配内存
        }//构造函数
        ~Array() {
            delete[] arr;//析构函数，释放内存
        }//析构函数
        Array(const Array& other) {
            size = other.size;
            arr = new T[size];
            for (int i = 0; i < size; i++) {
                arr[i] = other.arr[i];
            }//复制数组元素
        }//拷贝构造函数

        T& operator[](int index) {
            return arr[index];//返回数组中指定索引的值
        }//重载[]运算符

        Array& operator=(const Array& other) {
            if (this != &other) {//避免自赋值
                delete[] arr;//释放当前数组的内存
                size = other.size;
                arr = new T[size];
                for (int i = 0; i < size; i++) {
                    arr[i] = other.arr[i];
                }//复制数组元素
            }
            return *this;
        }//重载=运算符

        friend std::ostream& operator<<(std::ostream& os, const Array& arr) {
            for (int i = 0; i < arr.size; i++) {
                os << arr.arr[i] << " ";
            }//输出数组元素
            return os;
        }//重载<<运算符
};

int main() {
    Array<int> arr1(5);//创建一个大小为5的整数数组
    for (int i = 0; i < 5; i++) {
        arr1[i] = i;
    }
    cout << arr1 << endl;
    Array<int> arr2(5);
    arr2 = arr1;
    cout << arr2 << endl;
    return 0;
}

