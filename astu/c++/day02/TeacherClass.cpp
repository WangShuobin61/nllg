/* ************************************
        > 文件名: TeacherClass.cpp
        > 作者: 逆旅流光
        > 邮箱: wsb@vip.qq.com
        > 创建日期: 2025-04-01
        > 创建时间: 18:49:45
 *********************************** */

#include <iostream>
#include <cstring>

#define NAMESIZE 32

using namespace std;


class Teacher{
    private://受保护的
        int m_id;  //成员变量
        char *m_name;//成员变量
    private://私有
        static int m_cnt;  //静态成员变量 所有对象共享同一份数据 在编译阶段分配内存
    public://公有
        Teacher(int id, const char *name);//成员函数 构造函数
        Teacher(const Teacher &t);  //拷贝构造函数
        ~Teacher();                 //析构函数
        
        void setId(int id);//set方法 设置
        void setName(const char *name);//set方法 设置
        int getId()const;//get方法 获取
        char *getName()const;//get方法 获取

        //常函数： 成员函数的形参列表后加const 常函数中，不可以修改成员属性
        //成员属性声明时加关键字mutable后，在常函数中依然可以修改
        void show()const;

        //静态成员函数  所有对象共享同一份数据
        //静态成员函数只能访问静态成员变量
        static int getCnt();

        //友元函数  可以访问私有成员变量 但是不能访问私有成员函数 友元函数不是成员函数
        friend void displayPrivateInfo(const Teacher &t);
};

int Teacher::m_cnt = 0;//初始化静态成员变量 所有对象共享同一份数据  在编译阶段分配内存
//未初始化的静态成员变量在其他文件中不可访问 存储在bss段 声明周期为整个程序 值为0
//初始化的静态成员变量在其他文件中可以访问 存储在data段 生命周期为整个程序 

Teacher::Teacher(int id,const char *name):m_id(id){
    m_name = new char[NAMESIZE];//在堆区分配内存
    strncpy(m_name, name, NAMESIZE-1);//-1是为了防止越界
    m_name[NAMESIZE-1] = '\0';//字符串结尾 '\0',数组下标从0开始
    m_cnt++;
    cout << "构造函数调用" << endl;
}
Teacher::Teacher(const Teacher &t){
    m_id = t.m_id;
    m_name = new char[NAMESIZE];//在堆区分配内存
    strncpy(m_name, t.m_name, NAMESIZE-1);//-1是为了防止越界
    m_name[NAMESIZE-1] = '\0';//字符串结尾 '\0'
    m_cnt++;
    cout << "拷贝构造函数调用" << endl;
}
Teacher::~Teacher(){
    delete[] m_name;
    m_cnt--;
    cout << "析构函数调用" << endl;
}
void Teacher::show()const{
    cout << "id: " << m_id << " name: " << m_name << endl;
}
void Teacher::setId(int id){
    m_id = id;
}
void Teacher::setName(const char *name){
    m_name = new char[NAMESIZE];//在堆区分配内存
    strncpy(m_name, name, NAMESIZE-1);//-1是为了防止越界
    m_name[NAMESIZE-1] = '\0';//字符串结尾 '\0' 
}
int Teacher::getId()const{
    return m_id;
}
char* Teacher::getName()const{
    return m_name;
}

int Teacher::getCnt(){
    return m_cnt;
}
void displayPrivateInfo(const Teacher &t){
    cout << "id: " << t.m_id << " name: " << t.m_name << endl;
}

void test(){
    Teacher t1(1, "张三");
    Teacher t2(t1);
    Teacher t3(3, "李四");
    Teacher t4(4, "王五");
    Teacher *t5 = new Teacher(5, "赵六");
    t1.show();
    t2.show();
    t3.show();
    t4.show();
    cout << "Teacher::getCnt() = " << Teacher::getCnt() << endl;
    displayPrivateInfo(t1);
    displayPrivateInfo(t2);
    displayPrivateInfo(t3);
    displayPrivateInfo(t4);
    t4.setId(100);
    t4.setName("赵六");
    t4.show();
    displayPrivateInfo(t4);
    delete t5;
    cout << "Teacher::getCnt() = " << Teacher::getCnt() << endl;
    t5 = NULL;

}

int main(){
    test();
    return 0;
}