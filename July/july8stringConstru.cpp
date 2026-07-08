#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

void test01()
{
    string s1;
    const char* str1 = "hello world";
    string s2(str1);
    cout<<"s2 = "<<s2<<endl;

    string s3(s2);
    cout<<"s3 = "<<s3<<endl;

    string s4(4,'a');
    cout<<"s4 = "<<s4<<endl;
}
int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    test01();
    system("pause");
    return 0;
}