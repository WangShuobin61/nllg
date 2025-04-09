/* ************************************
   > 文件名: 2.cpp
   > 作者: 逆旅流光
   > 邮箱: wsb@vip.qq.com
   > 创建日期: 2025-04-08
   > 创建时间: 19:01:40
 *********************************** */
#include <iostream>
using namespace std;

void Print(int nIndex,bool bTrue=false)
{
    int i;
    for(i=0;i<5;i++)
    {
        if(bTrue)
            return ;
        if(i<nIndex)
            continue;
        else if(i==nIndex) 
            break;
    }
    // 修改引号为英文引号
    cout << "i=" << i << endl;
}
int main(int argc,char* argv[])
{
    Print(0);
    Print(1);
    Print(2);
    Print(3,true);
    return 0;
}

