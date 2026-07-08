#include <iostream>
#include <windows.h>
#include <string>
//#include "person.cpp"//第一种解决方式，直接包含源文件
using namespace std;

#include "person.hpp"
//第二种解决方法，讲.h和.cpp中的内容写到一起，将后缀名改为.hpp文件


//类模板成员函数类外实现
// template<class T1,class T2>
// class Person
// {
// public:
//     Person(T1 name,T2 age);
//     // {
//     //     this->m_Age = age;
//     //     this->m_Name = name;
//     // }

//     void showPerson();
//     // {
//     //     cout<<"姓名:"<<this->m_Name<<" 年龄:"<<this->m_Age<<endl;
//     // }

//     T1 m_Name;
//     T2 m_Age;
// };

// template<class T1,class T2>
// Person<T1,T2>::Person(T1 name,T2 age)
// {
//     this->m_Age = age;
//     this->m_Name = name;
// }

// template<class T1,class T2>
// void Person<T1,T2>::showPerson()
// {
//     cout<<"姓名:"<<this->m_Name<<" 年龄:"<<this->m_Age<<endl;
// }

void test01()
{
    Person<string,int> p("猪八戒",18);
    p.showPerson();
}

 
int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    test01();

    //test02();

    //test03();
    system("pause");
    return 0;       
}