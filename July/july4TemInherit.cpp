#include <iostream>
#include <windows.h>
using namespace std;

//类模板与继承
template<class T>
class Base
{
public:

    T m;
};

//class Son:public Base//错误，必须要知道父类中的T类型，才能继承给子类
class Son:public Base<int>
{

};

//如果想灵活的指定父类中T类型，子类也需要变为类模板
template<class T1,class T2>
class Son2:public Base<T1>
{
public:
    Son2()
    {
        cout<<"T1的数据类型为:"<<typeid(T1).name()<<endl;
        cout<<"T2的数据类型为:"<<typeid(T2).name()<<endl;
    }

    T2 obj;
};

void test01()
{
    Son2<int ,char> S2;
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