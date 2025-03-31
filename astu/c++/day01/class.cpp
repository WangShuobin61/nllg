#include <iostream>
#include <cstring>

#define NAMESIZE 32

using namespace std;

class Person{
    public:// 公有成员 可以在类外访问
        int id;
        char name[NAMESIZE]; 
        
        void show(void){
            cout << "id: " << id << endl;
            cout << "name: " << name << endl;
        }
};

int main(void){
    Person p1;
    p1.id = 1;
    strcpy(p1.name, "史新超");
    p1.show();

    Person *p2 = new Person;// 动态分配内存
    p2->id = 2;
    strcpy(p2->name, "杨乐天");
    p2->show();
    delete p2;
    p2 = NULL;
    
    return 0;
}
