/* ************************************
        > 文件名: HomeWork2.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-04-02
        > 创建时间: 21:37:25
 *********************************** */

#include <iostream>
using std::cin;
using std::cout;
using std::endl;
//using namespace std;


class DynamicArray {
private:
    int* arr;
    int capacity;
    int size;

    void resize(int new_capacity) {
        int* new_arr = new int[new_capacity];
        for (int i = 0; i < size; ++i) {
            new_arr[i] = arr[i];
        }
        delete[] arr;
        arr = new_arr;
        capacity = new_capacity;
    }

public:
    DynamicArray(int initial_capacity = 10) : capacity(initial_capacity), size(0) {
        arr = new int[capacity];
    }

    ~DynamicArray() {
        delete[] arr;
    }

    // 添加元素
    void push_back(int value) {
        if (size >= capacity) {
            resize(capacity * 2);
        }
        arr[size++] = value;
    }

    // 删除元素
    void pop_back() {
        if (size > 0) {
            --size;
        }
    }
    // 运算符重载
    int& operator[](int index) {
        if (index < 0 || index >= size) {
            throw std::out_of_range("Index out of range");
        }
        return arr[index];
    }
    int get_size() const { return size; }
    int get_capacity() const { return capacity; }
};
int main() {
    DynamicArray arr;

    // 测试push_back和扩容
    for (int i = 0; i < 15; ++i) {
        arr.push_back(i * 2);
    }
    // 测试[]运算符
    cout << "Elements: ";
    for (int i = 0; i < arr.get_size(); ++i) {
        cout << arr[i] << " ";
    }
    cout << endl;
    // 测试pop_back
    arr.pop_back();
    cout << "After pop_back, size: " << arr.get_size() << endl;
    return 0;
}

