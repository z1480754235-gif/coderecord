# 嵌入式八股学习记录：语言篇 — 04.C++

> 依据《【嵌入式八股-赛博二哈】精华版 v1.3》，按 PDF 原题号独立整理 C++ 篇。本篇已学习第51—56题及相关追问，第57题及之后待学习。以下示例用于面试复习，补充说明与 PDF 原文纠错单独标注。

## 第51题：面向对象的基本特征有哪些？

对应 PDF 第52页。面向对象编程（Object-Oriented Programming，OOP）的三大特性是封装、继承、多态；PDF 还列出抽象这一基本特征。

### 51.1 封装（Encapsulation）

将数据与操作数据的方法组织在类中，通过访问权限和公开接口隐藏内部实现，维护对象的有效状态。

~~~cpp
class Motor
{
private:
    int speed = 0;

public:
    void setSpeed(int value)
    {
        if (value >= 0 && value <= 3000)
            speed = value;
    }

    int getSpeed() const
    {
        return speed;
    }
};

Motor m;
// m.speed = 5000; // 错误，speed为private
// 可通过m.setSpeed(1000)和m.getSpeed()操作对象
~~~

### 51.2 继承（Inheritance）

派生类在基类基础上复用、扩展功能。公有继承还表达派生类与基类的 is-a 关系。

~~~cpp
#include <iostream>
using namespace std;

class Device
{
public:
    void init()
    {
        cout << "设备初始化" << endl;
    }
};

class LED : public Device
{
public:
    void on()
    {
        cout << "LED点亮" << endl;
    }
};

class Buzzer : public Device
{
public:
    void beep()
    {
        cout << "蜂鸣器响起" << endl;
    }
};

int main()
{
    LED led;
    led.init();
    led.on();

    Buzzer buzzer;
    buzzer.init();
    buzzer.beep();
}
~~~

两个派生类复用 Device 的 init()，分别提供自己的功能。

### 51.3 多态（Polymorphism）

同一个接口在不同情况下表现出不同的行为。

| 类型 | 确定时机 | 常见实现 |
|---|---|---|
| 静态多态 | 编译时 | 函数重载、模板 |
| 动态多态 | 运行时 | 虚函数 |

静态多态示例：

~~~cpp
void show(int a);
void show(double a);

// show(10)选择int版本
// show(3.14)选择double版本
~~~

动态多态示例：

~~~cpp
#include <iostream>
using namespace std;

class Device
{
public:
    virtual void start()
    {
        cout << "设备启动" << endl;
    }

    virtual ~Device() = default;
};

class LED : public Device
{
public:
    void start() override
    {
        cout << "LED点亮" << endl;
    }
};

class Buzzer : public Device
{
public:
    void start() override
    {
        cout << "蜂鸣器响起" << endl;
    }
};

int main()
{
    LED led;
    Buzzer buzzer;

    Device *p = &led;
    p->start(); // LED点亮

    p = &buzzer;
    p->start(); // 蜂鸣器响起
}
~~~

同样的 p->start() 根据对象的实际类型调用不同虚函数实现。

### 51.4 抽象（Abstraction）

抽取对象的必要属性和行为，忽略与当前问题无关的细节。例如抽象出设备共有的启动和停止接口：

~~~cpp
class Device
{
public:
    virtual void start() = 0;
    virtual void stop() = 0;

    virtual ~Device() = default;
};
~~~

抽象是一种设计思想，并非只能通过抽象类或纯虚函数实现。

### 51.5 与嵌入式 Linux 应用层的联系

以 i.MX6ULL 项目为背景，可以设想在 Qt/C++ 应用层设置统一的设备抽象接口，由 AP3216C、ICM20608、DHT11 等具体设备类实现。这是架构示意，不表示仓库中的实际项目已经采用这一结构。

| 特征 | 对应设计 |
|---|---|
| 封装 | 隐藏文件描述符与具体读写细节 |
| 继承 | 设备类继承共同基类 |
| 多态 | 统一接口调用不同设备的实现 |
| 抽象 | 提取 open/read/close 等共有操作 |

### 51.6 面试标准回答

面向对象的三大特性是封装、继承、多态，此外还包括抽象。封装将数据和方法组织起来并隐藏内部细节；继承用于复用已有类的功能并扩展；多态让同一个接口表现出不同的行为；抽象用于提取必要特征、忽略无关细节。

核心记忆：封装隐藏细节，继承复用代码，多态统一接口，抽象提取共性。

---

## 第52题：C++ 中的重载、重写（覆盖）和隐藏的区别

对应 PDF 第52—54页。

### 52.1 重载（Overload）

同一作用域中的同名函数，通过不同参数列表等条件区分，由编译器进行重载决议。

~~~cpp
#include <iostream>
using namespace std;

class A
{
public:
    void fun(int a)
    {
        cout << "int" << endl;
    }

    void fun(double a)
    {
        cout << "double" << endl;
    }

    void fun(int a, int b)
    {
        cout << "两个int参数" << endl;
    }
};

int main()
{
    A a;
    a.fun(10);     // int
    a.fun(3.14);   // double
    a.fun(10, 20); // 两个int参数
}
~~~

参数数量、类型或不同类型参数的排列顺序可以区分重载；非静态成员函数还可通过适当的 cv/ref 限定区分。仅返回值类型不同不能构成重载。

~~~cpp
int fun(int a);
// double fun(int a); // 错误：仅返回值不同
~~~

重载不要求 virtual，属于静态多态。

### 52.2 重写（Override）

派生类重新实现基类中的虚函数，实现动态多态。

~~~cpp
#include <iostream>
using namespace std;

class A
{
public:
    virtual void fun(int a)
    {
        cout << "A中的fun函数" << endl;
    }
    virtual ~A() = default;
};

class B : public A
{
public:
    void fun(int a) override
    {
        cout << "B中的fun函数" << endl;
    }
};

int main()
{
    A a;
    B b;

    A *p = &a;
    p->fun(10); // A中的fun函数

    p = &b;
    p->fun(10); // B中的fun函数
}
~~~

重写要求函数名、参数列表、cv/ref 限定符等满足匹配规则，异常说明也必须兼容。

对 PDF 的补充与纠错：

- 基类函数必须为虚函数，但派生类不必再次写 virtual。
- 推荐使用 override，编译器可检查是否真正重写了基类虚函数。
- 返回类型通常相同，也可以是符合条件的协变返回类型（例如类的指针或引用）。
- 将派生类的 fun(int) 错写成 fun(double) override 会编译失败。

### 52.3 隐藏（Hide）：参数相同，基类函数非虚

~~~cpp
#include <iostream>
using namespace std;

class A
{
public:
    void fun(int a)
    {
        cout << "A中的fun函数" << endl;
    }
};

class B : public A
{
public:
    void fun(int a)
    {
        cout << "B中的fun函数" << endl;
    }
};

int main()
{
    B b;
    b.fun(10);    // B中的fun函数
    b.A::fun(10); // A中的fun函数

    A *p = &b;
    p->fun(10);   // A中的fun函数
}
~~~

没有 virtual 时，调用基类的非虚成员函数不会依据实际对象类型动态分派。这里 p 的静态类型是 A*，因此调用 A::fun。

### 52.4 隐藏（Hide）：参数列表不同

~~~cpp
#include <iostream>
using namespace std;

class A
{
public:
    virtual void fun(int a)
    {
        cout << "A中的fun函数" << endl;
    }
};

class B : public A
{
public:
    void fun(const char *a)
    {
        cout << "B中的fun函数" << endl;
    }
};

int main()
{
    B b;
    b.fun("hello");
    // b.fun(10); // 错误：B中同名声明隐藏了A::fun(int)
    b.A::fun(10);

    A *p = &b;
    p->fun(10); // A::fun(int)，B未重写它
}
~~~

在 B 中找到 fun 这个名字后，普通成员名称查找不会自动继续寻找 A 的同名函数。之后才对找到的候选函数进行重载决议，所以 b.fun(10) 无法匹配 const char* 参数。

基类成员仍然存在，只是被派生类的同名声明隐藏。

### 52.5 如何解决函数隐藏？

方法一：显式指定作用域，b.A::fun(10)。

方法二：在派生类中使用 using 声明引入基类的函数名。

~~~cpp
class B : public A
{
public:
    using A::fun;

    void fun(const char *a)
    {
        std::cout << "B中的fun函数" << std::endl;
    }
};

// B b;
// b.fun(10);      // A::fun(int)
// b.fun("hello"); // B::fun(const char*)
~~~

### 52.6 对比与面试标准回答

| 对比 | 重载 | 重写 | 隐藏 |
|---|---|---|---|
| 作用域 | 同一作用域 | 基类与派生类 | 不同作用域 |
| 函数名 | 相同 | 相同 | 相同 |
| 参数列表 | 不同或其他合法重载条件 | 满足匹配规则 | 可以相同或不同 |
| virtual | 不要求 | 基类必须是虚函数 | 不要求 |
| 机制 | 重载决议 | 动态绑定 | 名称查找 |
| 多态 | 静态 | 动态 | 本身不是多态 |

严格来说，重写和名称隐藏并不互斥，派生类重写某个虚函数的同时也可能隐藏基类中其他同名重载。

核心记忆：同域不同参是重载，派生类实现基类虚函数是重写，派生类屏蔽基类同名函数是隐藏。

---

## 第53题：C++ 中类成员的访问权限和继承权限问题

对应 PDF 第54—55页。

成员访问权限决定谁可以访问成员；继承权限决定基类成员通过派生类访问时的权限。

### 53.1 三种成员访问权限

| 成员权限 | 本类内部 | 派生类内部 | 普通类外部 |
|---|---|---|---|
| public | 可以 | 可以 | 可以 |
| protected | 可以 | 可以（受保护成员访问规则限制） | 不可以 |
| private | 可以 | 不可直接访问 | 不可以 |

此处不考虑友元等特殊情况。派生类访问基类 protected 成员时还需满足对象表达式类型的限制，不能因此访问任意基类对象上的 protected 成员。

~~~cpp
class A
{
public:
    int a = 10;
protected:
    int b = 20;
private:
    int c = 30;
};

class B : public A
{
public:
    void show()
    {
        std::cout << a << std::endl; // 正确
        std::cout << b << std::endl; // 正确
        // std::cout << c << std::endl; // 错误
    }
};
~~~

类外可以直接访问 A 对象的 a，不能直接访问 b、c。

### 53.2 三种继承方式

| 基类成员 | public继承 | protected继承 | private继承 |
|---|---|---|---|
| public | public | protected | private |
| protected | protected | protected | private |
| private | 不可直接访问 | 不可直接访问 | 不可直接访问 |

以上是普通继承方式的访问规则，不考虑 using 等重新暴露成员的操作。

~~~cpp
class PublicB : public A
{
public:
    void show()
    {
        std::cout << a << ' ' << b << std::endl;
    }
};

class ProtectedB : protected A
{
public:
    void show()
    {
        std::cout << a << ' ' << b << std::endl;
    }
};

class PrivateB : private A
{
public:
    void show()
    {
        std::cout << a << ' ' << b << std::endl;
    }
};
~~~

三种情况下派生类内部都能访问 a、b，不能直接访问 c。普通外部代码只有通过 PublicB 对象才能直接访问 a；其他两种可以通过派生类自己的公开 show() 间接访问。

纠错：PDF 关于 private 继承使基类所有成员变为 private、protected 继承后基类 private 成员仍是派生类 private 成员的说法不严谨。基类私有成员始终由基类自身的访问规则管理，派生类不会因此获得直接访问权限。

### 53.3 protected 与 private 继承的区别：再次继承

~~~cpp
class A
{
public:
    int a = 10;
};

class B : protected A
{
};

class C : public B
{
public:
    void show()
    {
        std::cout << a << std::endl; // 正确
    }
};
~~~

如果 B 改为 private 继承 A，则 C 中的 show() 无法直接访问 a。保护继承允许后续派生类继续访问相应的保护成员，而私有继承不允许后续派生类直接访问这些成员。

### 53.4 基类的 private 成员是否存在于派生类对象中？

存在。基类的非静态私有数据成员仍属于派生类对象的基类子对象，只是派生类没有直接访问权限。

~~~cpp
#include <iostream>

class A
{
private:
    int a = 10;

public:
    int getA() const
    {
        return a;
    }
};

class B : public A
{
};

int main()
{
    B obj;
    std::cout << obj.getA() << '\n'; // 10
}
~~~

可以通过基类公开接口间接访问。不可访问不等于成员不存在。

### 53.5 class 与 struct 的默认权限

| 对比 | class | struct |
|---|---|---|
| 默认成员访问权限 | private | public |
| 默认继承权限 | private | public |

class B : A 等价于 class B : private A；struct B : A 等价于 struct B : public A。

### 53.6 面试标准回答

成员访问权限分为 public、protected 和 private。公有继承保持基类公有与保护成员原有权限；保护继承将两者变为 protected；私有继承将两者变为 private。无论哪种继承，派生类均不能直接访问基类的 private 成员。

核心记忆：通常的继承权限只能保持或降低基类可访问成员的访问权限；基类私有成员仍存在，但不可直接访问。

---

## 第54题：C++ 有哪几种构造函数？

对应 PDF 第55—57页。PDF 按五类介绍：默认构造、有参构造、拷贝构造、移动构造、转换构造。

| 类型 | 典型形式 | 用途 |
|---|---|---|
| 默认构造 | A() | 无需实参即可初始化 |
| 有参构造 | A(int value) | 通过参数初始化 |
| 拷贝构造 | A(const A& other) | 复制已有对象来初始化新对象 |
| 移动构造 | A(A&& other) | 从源对象移动数据或资源 |
| 转换构造 | A(int value) | 支持类型转换 |

构造函数名与类名相同，没有返回值类型。上述分类可以重叠，不是互斥的五种语法类别。

### 54.1 默认构造函数

~~~cpp
class A
{
private:
    int data;
public:
    A() : data(10) {}
};
~~~

A a; 调用默认构造函数。没有用户声明的构造函数时，编译器通常隐式声明默认构造函数（也可能因成员或基类条件而被定义为删除）。

已经声明有参构造函数时，不再自动提供默认构造函数。如有需要，可以显式声明 A() = default;。

纠错：默认构造函数不一定没有形参；只要能在没有实参的情况下调用即可。例如 A(int value = 10) 也可以是默认构造函数。

注意：默认构造函数并不保证所有内置类型成员自动初始化为零。

### 54.2 有参构造函数与成员初始化列表

~~~cpp
class A
{
private:
    int data;
public:
    A(int value) : data(value) {}
};

// A a(100);
~~~

A(int value) : data(value) 是直接初始化成员。A(int value) { data = value; } 则是在成员初始化阶段之后执行赋值。

对于类类型成员，初始化列表可能避免额外的默认构造和赋值；引用成员以及没有默认成员初始化器的 const 标量成员等通常必须通过初始化列表初始化。

### 54.3 拷贝构造函数

~~~cpp
#include <iostream>
using namespace std;

class A
{
private:
    int data;
public:
    A(int value) : data(value) {}

    A(const A &other) : data(other.data)
    {
        cout << "调用拷贝构造函数" << endl;
    }

    void show() const
    {
        cout << data << endl;
    }
};

int main()
{
    A a(100);
    A b(a);
    A c = a;
    b.show(); // 100
}
~~~

A b(a) 和 A c = a 都是在初始化新对象，不是拷贝赋值。

为什么通常使用 const A& other？

- 引用传参避免额外创建形参对象。
- const 允许接收 const 对象，并限制通过该引用修改源对象。
- A(A other) 这种按值接收同类对象的构造函数声明不合法；如果需要先拷贝实参再进行拷贝，会形成递归逻辑。

### 54.4 移动构造函数

C++11 引入移动语义。对于管理动态内存的对象，可以接管源对象已有的资源，而不是重新分配并复制全部数据。

~~~cpp
#include <iostream>
#include <utility>
using namespace std;

class A
{
private:
    int *ptr;

public:
    explicit A(int value) : ptr(new int(value))
    {
    }

    // 深拷贝：另行分配内存
    A(const A &other)
        : ptr(other.ptr ? new int(*other.ptr) : nullptr)
    {
        cout << "拷贝构造" << endl;
    }

    // 移动：直接接管地址
    A(A &&other) noexcept : ptr(other.ptr)
    {
        other.ptr = nullptr;
    }

    ~A()
    {
        delete ptr;
    }
};

int main()
{
    A a(100);
    A b(a);            // 拷贝构造
    A c(std::move(a)); // 移动构造
}
~~~

假设 a.ptr 原先为 0x1000，指向值为100的堆对象：

1. 拷贝构造 b：另行申请内存，复制100，a、b 管理不同资源。
2. 移动构造 c：将 0x1000 复制给 c.ptr，再将 a.ptr 置空，完成所有权转移。
3. a 仍然是有效对象，只是不再拥有这块内存；析构时 delete nullptr 不产生资源释放问题。

std::move 本身只是将表达式转换为可用于移动的右值类别，真正的资源转移发生在移动构造或移动赋值中。移动后的状态取决于具体类型，不是所有类型都会被清空。

noexcept 表示函数不会向外传播异常。此示例用于理解构造函数，未实现拷贝赋值和移动赋值；完整资源管理类应考虑 Rule of Five 或优先使用现成 RAII 成员（Rule of Zero）。

### 54.5 转换构造函数与 explicit

~~~cpp
class A
{
private:
    int data;
public:
    A(int value) : data(value) {}
};

A a = 100; // 从int隐式转换为A
~~~

如果不希望发生隐式转换：

~~~cpp
class A
{
public:
    explicit A(int value) {}
};

// A a = 100; // 错误
// A b(100);  // 正确
// A c{100};  // 正确
~~~

explicit 限制相应的隐式转换，但允许直接初始化。PDF 的 string 示例属于典型的单参数转换构造函数；现代 C++ 中转换构造并不局限于单参数形式。有参构造与转换构造可以重叠。

### 54.6 面试标准回答

常见构造函数有默认构造、有参构造、拷贝构造、移动构造、转换构造。默认构造无需实参，有参构造通过参数初始化，拷贝构造从已有对象初始化新对象，移动构造可减少不必要的资源复制，转换构造支持其他类型向当前类类型的转换，可用 explicit 禁止相应的隐式转换。

核心记忆：默认无实参，有参初始化，拷贝创建新对象，移动转移资源，explicit 限制隐式转换。

---

## 第55题：构造函数、拷贝构造函数和赋值操作符的区别

对应 PDF 第57—58页。

核心判断：目标对象是否已经存在，当前语句是初始化还是赋值。

| 对比 | 普通构造 | 拷贝构造 | 拷贝赋值 |
|---|---|---|---|
| 目标对象此前存在 | 否 | 否 | 是 |
| 作用 | 初始化新对象 | 根据已有对象初始化新对象 | 修改已有对象 |
| 示例 | A a(10); | A b = a; | b = a; |

### 55.1 完整对比程序

~~~cpp
#include <iostream>
using namespace std;

class A
{
private:
    int data;

public:
    A() : data(0)
    {
        cout << "默认构造" << endl;
    }

    A(int value) : data(value)
    {
        cout << "有参构造" << endl;
    }

    A(const A &other) : data(other.data)
    {
        cout << "拷贝构造" << endl;
    }

    A &operator=(const A &other)
    {
        if (this != &other)
        {
            data = other.data;
        }
        cout << "拷贝赋值" << endl;

        return *this;
    }
};

int main()
{
    A a;
    A b(100);
    A c = b;
    a = b;
    return 0;
}
~~~

预期输出：

~~~text
默认构造
有参构造
拷贝构造
拷贝赋值
~~~

A c = b 虽然有等号，但 c 正在被初始化，调用拷贝构造。a = b 的 a 已经创建，调用拷贝赋值运算符。

### 55.2 为什么判断 this != &other？

~~~cpp
A &operator=(const A &other)
{
    if (this != &other)
    {
        data = other.data;
    }
    return *this;
}
~~~

this 是当前对象的地址，&other 是赋值来源对象的地址。两者相同表示自赋值，例如 a = a;。

普通 int 成员自赋值通常无害；管理动态资源的类若先释放旧资源再从同一个对象读取，可能产生悬空访问等问题。检查自赋值或使用本身能安全处理自赋值的实现很重要。

### 55.3 为什么返回 A&，以及 return *this 的含义？

返回当前对象的引用，支持链式赋值并避免不必要的对象拷贝。

~~~cpp
A a(10), b(20), c(30);
a = b = c;
// 等价于 a.operator=(b.operator=(c));
~~~

赋值运算符右结合。b = c 先完成并返回 b 的引用，再由 a = b 完成后续赋值，三个对象的 data 都变为30。

this 是当前对象指针，*this 是当前对象。返回类型为 A& 时，return *this 返回当前对象的引用，而 return this 会发生类型不匹配。

### 55.4 对于拥有动态资源的类

拷贝构造：新对象此前没有需要处理的旧资源，可以直接根据拷贝语义初始化成员。

拷贝赋值：目标对象已经存在，可能持有旧资源，需要考虑旧资源的复用或释放、新资源的获取、自赋值和异常安全。

不一定要先释放再分配；可先准备新资源后再替换，或者采用 copy-and-swap。前面第47题手撕 SharedPtr 的拷贝赋值也体现了旧资源处理与共享所有权接管的区别。

### 55.5 面试标准回答

构造函数用于初始化新对象；拷贝构造函数使用已有对象初始化新对象；拷贝赋值运算符用于修改已经存在的对象。资源管理类的拷贝赋值还需要考虑旧资源、自赋值和异常安全。

核心记忆：无中生有是构造，以旧建新是拷贝构造，以旧换旧是拷贝赋值。

---

## 第56题：为什么一个类作为基类被继承，其析构函数必须是虚函数？

对应 PDF 第58—60页。严格来说，并非所有基类都必须有虚析构函数。关键场景是通过基类指针删除派生类对象。

### 56.1 非虚析构函数的问题

~~~cpp
#include <iostream>
using namespace std;

class Parent
{
public:
    Parent()
    {
        cout << "Parent构造函数" << endl;
    }

    ~Parent()
    {
        cout << "Parent析构函数" << endl;
    }
};

class Son : public Parent
{
public:
    Son()
    {
        cout << "Son构造函数" << endl;
    }

    ~Son()
    {
        cout << "Son析构函数" << endl;
    }
};

int main()
{
    Parent *p = new Son();

    // 错误用法：普通delete通过非虚析构的基类指针
    // 删除派生类对象，属于未定义行为。
    delete p;
}
~~~

此处 p 的静态类型为 Parent*，实际对象动态类型为 Son。

PDF 展示一种可能现象：

~~~text
Parent构造函数
Son构造函数
Parent析构函数
~~~

纠错：该删除操作属于未定义行为（Undefined Behavior，UB），并非 C++ 标准保证只调用 Parent 析构函数。此反例不应当作为正常资源释放代码运行。

如果 Son 负责管理 new int[100] 等资源，并在 ~Son() 中 delete[]，派生类析构函数未正确执行就可能导致资源泄漏，甚至其他严重问题。

### 56.2 解决方法：虚析构函数

~~~cpp
#include <iostream>
using namespace std;

class Parent
{
public:
    Parent()
    {
        cout << "Parent构造函数" << endl;
    }

    virtual ~Parent()
    {
        cout << "Parent析构函数" << endl;
    }
};

class Son : public Parent
{
public:
    Son()
    {
        cout << "Son构造函数" << endl;
    }

    ~Son() override
    {
        cout << "Son析构函数" << endl;
    }
};

int main()
{
    Parent *p = new Son();
    delete p;
    return 0;
}
~~~

预期输出：

~~~text
Parent构造函数
Son构造函数
Son析构函数
Parent析构函数
~~~

虚析构使普通 delete p 能依据实际对象类型启动正确的析构过程。先析构派生类，再析构基类，最后释放对象所占的动态存储。派生类析构函数自动具有虚函数特性，推荐写 override 进行检查。

### 56.3 构造与析构的顺序

在上述单继承示例中：

- 构造：Parent() → Son()。
- 析构：~Son() → ~Parent()。

派生类可能依赖基类成员，因此构造时先建立基类子对象，销毁时先清理派生类自身。更完整的成员、多个基类、虚基类顺序将在后续对应题目学习。

### 56.4 所有基类都必须声明虚析构函数吗？

| 场景 | 是否需要基类虚析构 |
|---|---|
| Parent *p = new Son(); delete p; | 普通多态删除需要 |
| Son *p = new Son(); delete p; | 不需要 |
| Son s; 局部对象正常析构 | 不需要 |
| 仅用于静态多态、不通过基类删除 | 通常不需要 |

如果基类支持通过其指针销毁派生类对象，常用公开虚析构；如果明确禁止这种删除，可考虑保护的非虚析构函数。

### 56.5 PDF 中的 CRTP

CRTP（Curiously Recurring Template Pattern，奇异递归模板模式）通过模板和继承实现静态多态，通常不需要虚函数动态分派。

~~~cpp
#include <iostream>

template <typename T>
class Base
{
public:
    void run()
    {
        static_cast<T *>(this)->runImpl();
    }

protected:
    ~Base() = default;
};

class Son : public Base<Son>
{
public:
    void runImpl()
    {
        std::cout << "Son run" << std::endl;
    }
};

int main()
{
    Son s;
    s.run();
}
~~~

补充与纠错：CRTP 仍属于继承关系，仍然可以存在指向派生类对象的基类指针。它不依赖动态分派，不代表可以通过非虚析构的基类指针安全删除派生类对象。示例将 Base 析构函数设为 protected，限制外部通过基类指针删除。模板部分后续再详细学习。

### 56.6 实际开发中的常见接口类写法

~~~cpp
class Device
{
public:
    virtual void open() = 0;
    virtual void close() = 0;

    virtual ~Device() = default;
};
~~~

virtual ~Device() = default; 表示使用默认生成的析构函数，并保留虚函数特性，适合需要支持多态销毁的 C++ 接口类。

### 56.7 面试标准回答

当基类用于动态多态，并允许通过基类指针删除派生类对象时，通常需要将基类析构函数声明为虚函数。否则普通 delete 操作可能产生未定义行为，导致派生类资源无法正确释放。虚析构能够根据实际对象类型正确启动析构过程，先析构派生类，再析构基类。不是所有继承关系都必须有虚析构函数。

核心记忆：构造先父后子，析构先子后父；普通多态删除需要虚析构。

---

> 学习进度：第51—56题已完成。下一题为第57题，尚未学习，不提前补录。
