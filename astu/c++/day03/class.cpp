#include <iostream>
#include <cstring>

#define NAMESIZE 32

using namespace std;

class Person{
    //private:// 私有成员 只能在类内访问
    protected:// 保护成员 只能在类内和子类访问
        int id;
        char name[NAMESIZE]; 
    public:// 公有成员 可以在类外访问
        void show(void){
            cout << "id: " << id << " name: " << name << endl;
        }
        void setId(int newId) { id = newId; }
        void setName(const char* newName) {
            strncpy(name, newName, NAMESIZE-1);
            name[NAMESIZE-1] = '\0';
        }
};

class Student : public Person{
    public:
        void test(){
            cout << "id: " << id << " name: " << name << endl;
        } 
};

int main(void){
    Person p1;
    p1.setId(1); // 使用公有方法设置
    p1.setName("史新超");
    p1.show();

    Person *p2 = new Person;// 动态分配内存
    p2->setId(2);
    p2->setName("杨乐天");
    p2->show();

    Student s1;
    s1.setId(3);
    s1.setName("李爱超");
    s1.show();

    delete p2;
    p2 = nullptr;
    
    return 0;
}
