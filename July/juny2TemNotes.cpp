#include <iostream>
#include <windows.h>
using namespace std;

 template<class T>
 void mySwap(T&a,T&b)
 {
    T temp = a;
    a = b;
    b = temp;
 }

 template<class T>
 void func()
 {
    cout<<"func函数调用"<<endl;
 }

 void test01()
 {
    int a = 10;
    int b = 20;
    //char c = 'c';
    //mySwap(a,c);1、自动类型推导，必须推导出一致的数据类型T才可以使用

    mySwap(a,b);

    cout<<"a = "<<a<<endl;
    cout<<"b = "<<b<<endl;
 }

 void test02()
 {
    //func();//模板必须要确定出T的数据类型，才可以使用
    func<int>();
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