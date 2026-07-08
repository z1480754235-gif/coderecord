#include <iostream>
#include <windows.h>
#include <string>
using namespace std;

//模板局限性
//   

class Person
{
public:

    Person(string name,int age)
    {
        this->m_Name = name;
        this->m_Age = age;
    }

    string m_Name;
    int m_Age;
};

template<class T>
bool mycompare(T &a,T &b)
{
    if(a == b)
    {
        return true;
    }
    else
    {
        return false;
    }
}

//利用具体化的Person版本实现代码，具体化优化调用
template<> bool mycompare(Person &p1,Person &p2)
{
    if(p1.m_Name == p2.m_Name && p1.m_Age == p2.m_Age)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void test01()
{
    // int a = 10;
    // int b = 10;
    // bool ret = mycompare(a,b);
    // if(ret)
    // {
    //     cout<<"a == b"<<endl;
    // }
    // else
    // {
    //     cout<<"a != b"<<endl;
    // }

    Person p1("Tom",18);
    Person p2("Tom",12);
    bool ret = mycompare(p1,p1);
    if(ret)
    {
        cout<<"p1 == p2"<<endl;
    }
    else
    {
        cout<<"p1 != p2"<<endl;
    }

}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    test01();

    // test02();

    system("pause");
    return 0;
} 
