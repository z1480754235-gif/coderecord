#include <iostream>
#include <windows.h>
#include <string>
using namespace std;

//类模板对象做函数参数
template<class T1,class T2>
class Person
{
public:
    Person (T1 name,T2 age)
    {
        this->m_Name = name;
        this->m_Age = age;
    }

    void showPerson()
    {
        cout<<"姓名："<<this->m_Name<<" 年龄："<<this->m_Age<<endl;
    }

    T1 m_Name;
    T2 m_Age;
};
//1、指定传入类型
void printperson1(Person<string,int> &p)
{
    p.showPerson();
}

void test01()
{
    Person<string,int> p1("孙悟空",18);

    printperson1(p1);
}

//2、参数模板化
template <class T1,class T2>
void printperson2(Person<T1,T2> &p)
{
    p.showPerson();
    cout<<"T1的类型为: "<<typeid(T1).name()<<endl;
    cout<<"T2的类型为: "<<typeid(T2).name()<<endl;
}

void test02()
{
    Person<string,int> p2("猪八戒",19);
    printperson2(p2);
}

//3、整个类模板化
template <class T>
void printperson3(T &p)
{
    p.showPerson();
    cout<<"T的数据类型为:"<<typeid(T).name()<<endl;
}

void test03()
{
    Person<string,int> p3("唐僧",20);
    printperson3(p3);
}
int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    //test01();

    //test02();

    test03();
    system("pause");
    return 0;
}