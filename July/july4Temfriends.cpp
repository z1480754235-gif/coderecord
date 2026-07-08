 #include <iostream>
 #include <windows.h>
 #include <string>
 using namespace std;

//提前让编译器知道Person类存在
template<class T1,class T2>
class Person;

template<class T1,class T2>
void printPerson2(Person<T1,T2> p)
{
    cout<<"类外实现 --- 姓名："<<p.m_Name<<" 年龄:"<<p.m_Age<<endl;
}

template<class T1,class T2>
class Person
{
    //全局函数，类内实现
    friend void printPerson1(Person<T1,T2> p)
    {
        cout<<"姓名: "<<p.m_Name<<" 年龄: "<<p.m_Age<<endl;
    }

    //全局函数 类外实现
    //加空模板参数列表
    //如果全局函数 是类外实现，需要让编译器提前知道这个函数的存在
    friend void printPerson2<>(Person<T1,T2> p);
public:
    Person(T1 name,T2 age)
    {
        this->m_Age = age;
        this->m_Name = name;
    }

private:
    T1 m_Name;
    T2 m_Age;
};


void test01()
{
    Person<string,int> p1("Tom",20);

    printPerson1(p1);
}

void test02()
{
    Person<string,int> p2("Jerry",20);

    printPerson2(p2);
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

 //全局函数类外实现，类外实现的全局函数模板想做友元，需要先声明类模板、再声明函数模板、最后在类中用 printPerson2<> 绑定这个函数模板。