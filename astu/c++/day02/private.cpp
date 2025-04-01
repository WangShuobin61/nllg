/* ************************************
        > 文件名: private.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-04-01
        > 创建时间: 09:31:15
 *********************************** */

#include <iostream>
#include <cstring>
using std::cin;
using std::cout;
using std::endl;
using namespace std;

#define NAMESIZE 32

class Person {
    private:
    //protected
        int m_id;
        char m_name[NAMESIZE];
    public:
        Person(){cout << "Person()called" << endl;};
        Person(int id, const char *name);
        Person(const Person &p);
        void show();
        void setId(int id);
        void setName(const char *name);
};
Person::Person(int id,const char *name){
    setId(id);
    setName(name);
};
Person::Person(const Person &p){
    cout << "Person(const Person &p)called" << endl;
    m_id = p.m_id;
    strncpy(m_name,p.m_name,NAMESIZE);
}
void Person::show(){
    cout<<m_id<<" "<<m_name<<endl;
}
void Person::setId(int id){
    m_id = id;
}
void Person::setName(const char *name){
    strncpy(m_name,name,NAMESIZE);
}
int main(void){
    

    Person *p = new Person;
    Person *p2 = new Person(22,"张三");
    p->setId(1);
    p->setName("John");
    Person *p3 = new Person(*p);

    // 显示对象信息
    p->show();
    p2->show();
    p3->show();
    delete p;
    delete p2;
    delete p3;
    p = NULL;
    p2 = NULL;
    p3 = NULL;
    return 0;
}























