#include <iostream>
#include <cstdio>
#include <limits>

using namespace std;

namespace nllg{
    string name;
    string introduction;
}

int main(void){
    int num,num2;
    std::cout << "Hello, world!" << std::endl;
    std:printf("Hello，请输入两个整数：\n");
    
    std::cin >> num >> num2;
    std::cout << "你输入的数是：" << num << "+" << num2 << "=" << num+num2 << std::endl;
    
    cout << "请输入你的名字：" << endl;
    cin >> nllg::name;
    cout << "你好，" << nllg::name << "!" << endl;

    // 清除输入缓冲区中的换行符
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    cout << "请输入你的简介：";
    getline(cin, nllg::introduction);// 读取整行输入，包括空格
    cout << "你的简介是：" << nllg::introduction << endl;
    return 0;
}