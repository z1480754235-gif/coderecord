#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

void test01()
{
    string str1 = "abcdefde";
    int pos = str1.find("de");
    
    if(pos == -1)
    {
        cout<<"未找到字符串"<<endl;
    }
    else
    {
        cout<<"找到字符串,pos = "<<pos<<endl;
    }
    //rfind和find区别
    //rfind从右往左查找 find从左往右查找
    int pos1 = str1.rfind("de");
    cout<<"pos1 = "<<pos1<<endl;

}

//替换
void test02()
{
    string str1 = "abcdefg";

    string str2 = "hello world";

    str1.replace(1,3,str2);
    cout<<"str1 = "<<str1<<endl;

    str1.replace(1,3,"1111");//从1号位置起3个字符替换为"1111"

    cout<<"str1 = "<<str1<<endl;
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