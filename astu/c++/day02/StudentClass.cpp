/* ************************************
        > 文件名: StudentClass.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-04-01
        > 创建时间: 11:42:13
 *********************************** */

#include <iostream>
#include <cstring>
using std::cin;
using std::cout;
using std::endl;
using namespace std;
#define NAMESIZE 32

class Student{
private:
    int id;
    char* name;
    int age;
    double score;
public:
    Student(int id, const char* name, int age, double score);
    Student(const Student &s);
    ~Student();
    void displayInfo();
};

Student::Student(int id, const char* name, int age, double score):id(id), age(age), score(score)
{
    this->name = new char[NAMESIZE];
    strncpy(this->name,name,NAMESIZE-1);
    this->name[NAMESIZE - 1] = '\0';
}
// 拷贝构造函数定义
Student::Student(const Student &s) : id(s.id), age(s.age), score(s.score) {
    this->name = new char[NAMESIZE];
    strncpy(this->name, s.name, NAMESIZE - 1);
    this->name[NAMESIZE - 1] = '\0';
}

// 析构函数定义
Student::~Student() {
    delete[] name;
}

// 学员信息展示方法定义
void Student::displayInfo() {
    cout << "ID: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Age: " << age << endl;
    cout << "Score: " << score << endl;
}

int main() {
    Student s1(1, "John", 20, 85.5);
    Student s2(s1);

    cout << "Student 1 information:" << endl;
    s1.displayInfo();

    cout << "\nStudent 2 information:" << endl;
    s2.displayInfo();

    return 0;
}




























