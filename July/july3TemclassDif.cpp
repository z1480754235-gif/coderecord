#include <iostream>
#include <windows.h>
#include <string>
using namespace std;

template<class NameType,class AgeType = int>
class Person
{
public:
    Person(NameType name,AgeType age)
    {
        this->m_Name = name;
        this->m_Age = age;
    }

    void showPerson()
    {
        cout<<"name = "<<this->m_Name<<" age = "<<this->m_Age<<endl;
    }

    NameType m_Name;
    AgeType m_Age;
};

//1、类模板没有自动类型推导使用方式
void test01()
{
    //Person p("孙悟空",18);错误，无法用自动类型推导
    Person<string,int> p("孙悟空",18);

    p.showPerson();
}

//2、类模板在模版参数列表中可以有默认参数
void test02()
{
    Person<string> p1("猪八戒",19);
    p1.showPerson();
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    test01();
    test02();
    system("pause");
    return 0;
}