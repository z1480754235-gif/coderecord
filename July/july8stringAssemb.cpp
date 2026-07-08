#include <iostream>
#include <string>
#include <windows.h>
using namespace std;


void test01()
{
    string str1 = "我";
    str1 += "爱玩游戏";
    cout<<"str1 = "<<str1<<endl;

    str1 += ':';
    cout<<"str1 = "<<str1<<endl;

    string str2 = " LOL DNF";
    str1 += str2;
    cout<<"str1 = "<<str1<<endl;

    string str3 = "I";
    str3.append(" love ");
    cout<<"str3 = "<<str3<<endl;

    str3.append("game abcde",4);
    cout<<"str3 = "<<str3<<endl;

    // str3.append(str2);
    // cout<<"str3 = "<<str3<<endl;

    str3.append(str2,0,4);//参数2，从哪个位置开始截取，参数3，截取几个字符
    cout<<"str3 = "<<str3<<endl;
    
}


int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    test01();

    system("pause");
    return 0;
}