#include <iostream>
#include <windows.h>
using namespace std;

//函数模板
template<typename T>
void mySwap(T &a,T &b)
{
    T temp = a;
    a = b;
    b = temp;
}

void test01()
{
    int a = 10;
    int b = 20;

    //mySwap(a,b);自动类型推导
    // cout<<"a = "<<a<<endl;
    // cout<<"b = "<<b<<endl;

    mySwap<int>(a,b);//显示指定类型 
    cout<<"a = "<<a<<endl;
    cout<<"b = "<<b<<endl;
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    test01();

    system("pause");

    return 0;
}