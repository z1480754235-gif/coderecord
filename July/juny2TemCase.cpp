#include <iostream>
#include <windows.h>
using namespace std;

template<class T>
void mySwap(T&a,T&b)
{
    T team = a;
    a = b;
    b = team;
}

template<class T>
void mySort(T arr[],int len)
{
    for(int i = 0;i < len;i++)
    {
        int Max = i;
        for(int j = i+1;j < len;j++)
        {
            if(arr[j] > arr[Max])
            {
                Max = j;
            }
        }

        if(Max != i)
        {
            mySwap(arr[i],arr[Max]);
        }
    }
}

template<class T> 
void printArray(T arr[],int len)
{
    for(int i = 0;i < len;i++)
    {
        cout<<arr[i]<<" ";
    }
    cout<<endl;
}

void test01()
{
    char charArr[] = "badcfe";
    int num;
    num = sizeof(charArr) / sizeof(char);

    mySort(charArr,num);
    printArray(charArr,num);
}

void test02()
{
    int intArr[] = {3,5,7,29,56,6,1};
    int num;
    num = sizeof(intArr) / sizeof(int);

    mySort(intArr,num);
    printArray(intArr,num);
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