#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

void test01()
{
    string str1 = "hello";
    string str2 = "xello";//按ASCII码值逐个对比
    
    if(str1.compare(str2) == 0)
    {
        cout<<"str1等于str2"<<endl;
    }
    else if(str1.compare(str2) > 0)
    {
        cout<<"str1大于str2"<<endl;
    }
    else
    {
        cout<<"str1小于str2"<<endl;
    }

}


int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    test01();

    system("pause");
    return 0;
}