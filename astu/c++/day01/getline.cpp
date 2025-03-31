#include <iostream>
#include <string>

int main() {
    std::string fullName;
    std::cout << "请输入你的全名: ";
    std::getline(std::cin, fullName); // 读取一行，包括空格
    std::cout << "你好, " << fullName << "!" << std::endl;
    return 0;
}