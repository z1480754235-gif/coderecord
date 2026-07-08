#include <iostream>
#include <string>
#include <windows.h>
using namespace std;
void test01()
{
    string str = "abcdef";
    string subStr = str.substr(3,3);//参数1为起始位置，参数2为取的字符数量
    cout<<"subStr = "<<subStr<<endl;
}

void test02()
{
    string email = "zhangjuzheng@email.com";
    int pos = email.find("@");
    cout<<pos<<endl;
    string userName = email.substr(0,pos);
    cout<<userName<<endl;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    //test01();
    test02();

    system("pause");
    return 0;
}