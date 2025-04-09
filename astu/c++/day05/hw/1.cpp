#include<iostream>
void main()
{
    void swap();
    extern int a,b;
    a=3;
    b=10;
    swap();
    cout<<"a="<<a<<",b="<<b<<endl;
}
int a,b;
void swap()
{
    int temp;
    temp=a;
    a=b;
    b=temp;
}
