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
    static double sum_score;
    static int cnt;
public:
    Student(int id, const char* name, int age, double score);
    Student(const Student &s);
    ~Student();
    void displayInfo();
    static void displayAverageScore(); 
    friend void displayPrivateInfo(const Student &s);
    double getScore() const;
};

double Student::sum_score = 0;
int Student::cnt = 0;

Student::Student(int id, const char* name, int age, double score):id(id), age(age), score(score)
{
    this->name = new char[NAMESIZE];
    strncpy(this->name,name,NAMESIZE-1);
    this->name[NAMESIZE - 1] = '\0';
    sum_score += score;
    cnt++;
}
// 拷贝构造函数定义
Student::Student(const Student &s) : id(s.id), age(s.age), score(s.score) {
    this->name = new char[NAMESIZE];
    strncpy(this->name, s.name, NAMESIZE - 1);
    this->name[NAMESIZE - 1] = '\0';

    sum_score += s.score;
    cnt++;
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

// 静态成员函数实现
void Student::displayAverageScore() {
    if (cnt > 0) {
        cout << "学员数: " << cnt << endl;
        cout << "学员总成绩: " << sum_score << endl;
        cout << "学员平均成绩: " << sum_score / cnt << endl;
    } else {
        cout << "No students yet." << endl;
    }
}

int main() {
    Student s1(1, "史新超", 22, 59.8);
    Student s2(s1);
    Student s3(3, "李爱超", 38, 9.8);
    Student s4(4, "王烁", 21, 99.8);

    cout << "Student 1 information:" << endl;
    s1.displayInfo();

    cout << "\nStudent 2 information:" << endl;
    s2.displayInfo();

    cout << "\nStudent 3 information:" << endl;
    s3.displayInfo();

    cout << "\nStudent 4 information:" << endl;
    s4.displayInfo();

    Student::displayAverageScore();

    return 0;
}




























