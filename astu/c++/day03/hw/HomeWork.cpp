/* ************************************
        > 文件名: HomeWork.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-04-02
        > 创建时间: 21:31:52
 *********************************** */

#include <iostream>
using std::cin;
using std::cout;
using std::endl;
//using namespace std;

class Animal {
protected:
    std::string name;
public:
    Animal(const std::string &n) : name(n) {}
    virtual void makeSound() const {
        cout << "Animal sound" << endl;
    }
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    Dog() : Animal("Dog") {}
    void makeSound() const override {
        cout << name << " says: Wang Wang!" << endl;
    }
};

class Cat : public Animal {
public:
    Cat() : Animal("Cat") {}
    void makeSound() const override {
        cout << name << " says: Miao Miao!" << endl;
    }
};

int main() {
    Animal* animals[] = {
        new Dog(),
        new Cat(),
        new Cat(),
        new Dog()
    };

    for (Animal* animal : animals) {
        animal->makeSound();
        delete animal;
    }
    return 0;
}

