#include <iostream>
#include <string>
#include <windows.h>
using namespace std;
#include <vector>

//存放自定义类型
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

void test01()
{
    vector<Person> v;

    Person p1("孙悟空",20);
    Person p2("猪八戒",10);
    Person p3("沙和尚",30);
    Person p4("白骨精",540);

    v.push_back(p1);
    v.push_back(p2);
    v.push_back(p3);
    v.push_back(p4);

    for(vector<Person>::iterator it = v.begin();it != v.end();it++)
    {
        cout<<"姓名:"<<(*it).m_Name<<" 年龄:"<<(*it).m_Age<<endl;
        cout<<"姓名:"<<it->m_Name<<" 年龄:"<<it->m_Age<<endl;

    }

}
  
//存放自定义类型指针

void test02()
{
    vector<Person*> v;

    Person p1("孙悟空",20);
    Person p2("猪八戒",10);
    Person p3("沙和尚",30);
    Person p4("白骨精",540);

    v.push_back(&p1);
    v.push_back(&p2);
    v.push_back(&p3);
    v.push_back(&p4);

    for(vector<Person *>::iterator it = v.begin();it != v.end();it++)
    {
        cout<<"姓名:"<<(*it)->m_Name<<" 年龄:"<<(*it)->m_Age<<endl;//(*it)类型跟vector<Person *>里的一样
    }
}


int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    // test01();
    test02();
    system("pause");
    return 0;
}