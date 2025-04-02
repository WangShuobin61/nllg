/* ************************************
        > 文件名: WorkerClass.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-04-02
        > 创建时间: 14:14:06
 *********************************** */

#include <iostream>
#include <cstring>
#define NAMESIZE 32

using std::cin;
using std::cout;
using std::endl;
//using namespace std;

class Person{
    protected:
        int m_id;
        char m_name[NAMESIZE];
    public:
        virtual void showinfo(){
            cout << "身份证号: " << m_id << " 姓名: " << m_name << endl;
        }
        Person(int id, const char* name):m_id(id){
            strncpy(m_name, name, NAMESIZE-1);
            m_name[NAMESIZE-1] = '\0';
        }
        ~Person(){}
};
class Worker:public Person{
        private:
            int m_salary;
        public:
            void showinfo(){
                cout << "工号: " << m_id << " 姓名: " << m_name << " 工资:" << m_salary << endl;
            }
            Worker(int id, const char* name, int salary):Person(id, name), m_salary(salary){}
            ~Worker(){}
};
int main(){
    Person p1(1, "史新超");
    p1.showinfo();
    Person *p2 = new Person(2, "李爱超");
    p2->showinfo();
    Worker w1(1, "史新超", 50);
    w1.showinfo();
    Worker *w2 = new Worker(2, "李爱超", 66000);
    w2->showinfo();
    Person *p3 = new Worker(3, "康晓超", 9000);
    p3->Person::showinfo();
    *p3 = *w2;
    p3->Person::showinfo();
    *p3 = p1;
    p3->Person::showinfo();

    delete p3;
    p3 = nullptr;
    delete p2;
    p2 = nullptr;
    delete w2;
    w2 = nullptr;

    return 0;
}