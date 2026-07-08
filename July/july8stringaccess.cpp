#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

void test01()
{
      string str1 = "hello world";//通过[]访问单个字符
    //   for(int i = 0;i < str1.size();i++)
    //   {
    //     cout<<str1[i]<<" ";
    //   }
    //   cout<<endl;

      for(int i = 0;i < str1.size();i++)//通过at访问单个字符
      {
        cout<<str1.at(i)<<" ";
      }
      cout<<endl;

      //修改单个字符
      str1[0] = 'x';
      cout<<"str1 = "<<str1<<endl;
      str1.at(1) = 'x';
      cout<<"str1 = "<<str1<<endl;
}


int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    test01();

    system("pause");
    return 0;
}