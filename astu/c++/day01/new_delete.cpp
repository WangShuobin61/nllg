#include <iostream>

using namespace std;

int main(void){

    int *p = new int;
    int *arr = new int[10];
    *p = 10;
    for(int i = 0; i < 10; i++){
        arr[i] = i+1;
    }
    cout << *p << endl;
    for(int i = 0; i < 10; i++)
        cout << arr[i] << " ";
    cout << endl;
    
    delete p;     // 释放单个int类型的内存
    delete[] arr; // 释放int数组的内存
    p = NULL;  // 防止野指针
    arr = NULL;// 防止野指针


    return 0;
}