#include <iostream>
#include <windows.h>
using namespace std;
//普通函数与函数模板区别
//1、普通函数调用可以发生隐式类型转换
//2、函数模板 用自动类型推导，不可以发生隐式类型转换
//3、函数模板 用显示指定类型，可以发生隐式类型转换

//普通函数
int myAdd01(int a,int b)
{
    return a + b;
}

template<class T>
T myAdd02(T a,T b)
{
    return a + b;
}
 
void test01()
{
    int a = 10;
    //int b = 20;
    char c = 'd';//100

    cout<<myAdd01(a,c)<<endl;
}

void test02()
{
    int a = 20;
    char c = 'c';

    //cout<<myAdd02(a,c)<endl;报错，使用自动类型推导时，不会发生隐式类型转换

    cout<<myAdd02<int>(a,c)<<endl;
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