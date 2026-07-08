#include <iostream>
using namespace std;
#include <vector>
#include <windows.h>
#include <algorithm>

void myPrint(int val)
{
    cout<<val<<endl;
}

void test01()
{
    vector<int> v;//创建一个vector容器，数组

    //向容器中插入数据
    v.push_back(10);
    v.push_back(30);
    v.push_back(40);
    v.push_back(110);

    //通过迭代器访问容器中的数据
    vector<int>::iterator itBegin = v.begin(); //起始迭代器，指向容器中的第一个元素
    vector<int>::iterator itEnd = v.end(); //结束迭代器，指向容器中最后一个元素的下一个位置

    // while(itBegin != itEnd)//第一种遍历方式
    // {
    //     cout<<*itBegin<<endl;
    //     itBegin++;
    // }

    // for(vector<int>::iterator it = v.begin();it != v.end();it++)//第二种遍历方式
    // {
    //     cout<<*it<<endl;
    // }

    for_each(v.begin(),v.end(),myPrint);//第三种遍历方式 利用STL提供遍历算法

    
}

int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    test01();
    system("pause");
    return 0;
}