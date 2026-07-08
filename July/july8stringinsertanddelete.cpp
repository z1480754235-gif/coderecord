#include <iostream>
#include <string>
#include <windows.h>
using namespace std;
//字符串 插入与删除

void test01()
{
    string str = "hello";
    str.insert(1,"111");//参数1为插入的位置，参数2为插入的字符
    cout<<"str = "<<str<<endl;

    str.erase(1,3);//参数1为删除的位置，参数2为删除的字符数
    cout<<"str = "<<str<<endl;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    test01();

    system("pause");
    return 0;
}