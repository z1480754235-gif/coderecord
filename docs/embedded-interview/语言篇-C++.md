# 嵌入式八股学习记录：语言篇 — 04.C++

> 依据《【嵌入式八股-赛博二哈】精华版 v1.3》，按 PDF 原题号独立整理 C++ 篇。本篇第51—71题及相关追问已全部学习完成。第72题进入硬件相关篇。以下示例用于面试复习，补充说明与 PDF 原文纠错单独标注。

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

## 第57题：构造函数一般不定义为虚函数的原因

对应 PDF 第60页。

C++ 构造函数不能声明为 virtual。这是语言规则。构造函数用于创建并初始化对象；虚函数用于在对象处于相应生命周期阶段时，根据动态类型进行动态分派。对象创建时，具体要创建的类型已经由构造表达式确定，不需要通过虚函数机制选择构造函数。

### 57.1 构造函数与虚函数的职责不同

~~~cpp
class A
{
public:
    // virtual A(); // 错误：构造函数不能是虚函数
    A() {}
    virtual void fun() {}
    virtual ~A() = default;
};
~~~

- 构造函数：初始化指定类型的对象。
- 虚成员函数：允许通过基类指针或引用调用时，根据对象动态类型进行分派。
- 析构函数：可以是虚函数，以支持通过基类指针销毁派生类对象。

### 57.2 构造函数中可以调用虚函数吗？

可以，但构造和析构期间的虚函数调用不会分派到尚未构造完成的更深层派生类。

~~~cpp
#include <iostream>
using namespace std;

class A
{
public:
    A()
    {
        fun();
    }

    virtual void fun()
    {
        cout << "A::fun" << endl;
    }

    virtual ~A() = default;
};

class B : public A
{
public:
    B()
    {
        fun();
    }

    void fun() override
    {
        cout << "B::fun" << endl;
    }
};

int main()
{
    B b;
    A *p = &b;
    p->fun();
}
~~~

预期输出：

~~~text
A::fun
B::fun
B::fun
~~~

解释：

1. 构造 B 时先进入 A 的构造阶段，此时在 A 构造函数中调用 fun()，调用 A::fun。
2. 随后进入 B 的构造函数体，此时调用 B::fun。
3. B 完整构造后，通过 A* 指向 B 对象调用虚函数，动态分派到 B::fun。

补充纠正：不能简单说“构造函数执行时虚函数表和虚函数表指针还没有建立”。vptr/vtable 是常见 ABI 的实现机制，构造期间会随着构造阶段建立相应的动态类型行为。关键语言规则是：构造函数中虚函数调用的分派目标受当前构造阶段限制，不会调用更深层、尚未构造的派生类重写版本。

### 57.3 工厂模式是不是虚构造函数？

不是。C++ 不支持真正的虚构造函数。工厂模式可以通过普通静态成员函数、自由函数或虚成员函数等机制，根据条件创建并返回不同派生类对象，但实际构造仍然调用具体类型的构造函数。

### 57.4 面试标准回答

C++ 构造函数不能声明为虚函数，因为构造函数负责创建和初始化指定类型的对象，而虚函数用于对象构造完成后通过基类指针或引用实现动态分派。对象创建时具体类型已经确定，不需要通过虚函数选择构造函数。构造函数内部虽然可以调用虚函数，但调用不会分派到尚未构造完成的更深层派生类。

核心记忆：构造函数不能 virtual；构造期间调用虚函数，只在当前构造阶段分派。

---

## 第58题：构造函数、析构函数的执行顺序？构造函数和拷贝构造的内部都干了什么？

对应 PDF 第61页。

### 58.1 构造顺序

对于普通非委托构造、非虚继承的常见场景，初始化顺序为：

1. 虚基类（如果存在，按规定的深度优先、从左到右顺序）。
2. 直接基类（按基类在基类列表中的声明顺序）。
3. 非静态数据成员（按它们在类中的声明顺序，而不是初始化列表书写顺序）。
4. 执行当前类构造函数体。

在简单单继承场景中，可以记忆为：先基类，再成员，最后执行派生类构造函数体。

~~~cpp
#include <iostream>
using namespace std;

class A
{
public:
    A()  { cout << "A构造" << endl; }
    ~A() { cout << "A析构" << endl; }
};

class Member
{
private:
    const char *name;

public:
    Member(const char *n) : name(n)
    {
        cout << name << "构造" << endl;
    }

    ~Member()
    {
        cout << name << "析构" << endl;
    }
};

class B : public A
{
private:
    Member m1;
    Member m2;

public:
    B() : A(), m1("m1"), m2("m2")
    {
        cout << "B构造" << endl;
    }

    ~B()
    {
        cout << "B析构" << endl;
    }
};

int main()
{
    B b;
}
~~~

预期输出：

~~~text
A构造
m1构造
m2构造
B构造
B析构
m2析构
m1析构
A析构
~~~

### 58.2 析构顺序

析构顺序与构造顺序相反：

1. 执行派生类析构函数体。
2. 销毁非静态数据成员，按声明顺序的逆序。
3. 销毁直接基类，按构造顺序的逆序。
4. 最后销毁虚基类。

因此，简单单继承可记忆为：先派生类析构，再成员逆序析构，最后基类析构。

### 58.3 成员初始化顺序由什么决定？

由成员在类中的声明顺序决定，而不是初始化列表的书写顺序。

~~~cpp
class B
{
private:
    Member m1;
    Member m2;

public:
    B() : m2("m2"), m1("m1") {}
};
~~~

即使初始化列表先写 m2，实际仍先构造 m1，再构造 m2。建议初始化列表顺序与成员声明顺序一致，避免误解和编译器警告。

### 58.4 构造函数内部做了什么？

构造过程大致包括：

- 初始化虚基类和直接基类（适用时）。
- 初始化非静态数据成员。
- 对具有虚函数的类，在常见 ABI 实现中设置当前构造阶段所需的虚函数分派状态。
- 执行构造函数体。

构造函数负责初始化对象，并不意味着构造函数本身负责分配整个对象的存储空间。例如 new B() 会先取得存储空间，再在该存储空间中构造对象。

### 58.5 拷贝构造函数内部做了什么？

拷贝构造函数用已有对象初始化一个新对象。通常需要处理：

1. 普通成员：复制相应值。
2. 裸指针成员：默认拷贝通常复制地址值；如果对象需要独立拥有资源，需设计深拷贝或使用合适的资源管理类型。
3. 类类型成员：调用对应成员的拷贝构造函数。
4. 基类子对象：调用相应基类的拷贝构造函数。
5. 引用成员：新对象的引用成员会绑定到源对象的引用成员所引用的同一个对象，并不会自动改为引用新对象自身。

### 58.6 面试标准回答

构造时先初始化基类，再按声明顺序初始化成员，最后执行派生类构造函数体；析构顺序与构造顺序相反。拷贝构造函数根据已有对象初始化新对象，普通成员逐成员复制，类类型成员和基类子对象调用各自的拷贝构造函数，裸指针默认只复制地址，不会自动深拷贝。

核心记忆：先基类、再成员、后构造函数体；析构反过来；成员顺序看声明。

---

## 第59题：浅拷贝和深拷贝的区别

对应 PDF 第61—62页。

### 59.1 浅拷贝（Shallow Copy）

浅拷贝对对象成员进行逐成员复制。对于裸指针成员，复制的是指针保存的地址，不会自动复制指针指向的动态内存。

~~~cpp
class Student
{
public:
    char *name;

    Student(const Student &s)
    {
        name = s.name; // 浅拷贝：复制地址
    }
};
~~~

如果两个对象都认为自己拥有这块内存，并在析构时分别释放，就可能发生重复释放（double free）。一个对象释放资源后，另一个对象保存的指针也会成为悬空指针。

注意：浅拷贝不必然错误。如果指针是非拥有式观察指针，或资源由其他机制统一管理，复制地址可能是合理的。问题在于不清晰或错误的资源所有权。

### 59.2 深拷贝（Deep Copy）

对于需要独立拥有的动态资源，深拷贝会为新对象另行申请资源，并复制原资源中的数据。这样两个对象各自管理自己的内存，互不共享该资源。

### 59.3 Student 深拷贝示例

PDF 原示例中有几处代码问题：new char(20) 只创建一个 char 并初始化为数值20，不是申请20个字符；字符数组应使用 new char[n]，对应 delete[]；复制字符串时还需要为结尾的空字符预留空间。

下面给出修正后的教学示例：

~~~cpp
#include <iostream>
#include <cstring>
using namespace std;

class Student
{
private:
    int num;
    char *name;

public:
    Student(int n, const char *s) : num(n)
    {
        name = new char[strlen(s) + 1];
        strcpy(name, s);
    }

    // 深拷贝构造
    Student(const Student &s) : num(s.num)
    {
        name = new char[strlen(s.name) + 1];
        strcpy(name, s.name);
    }

    // 深拷贝赋值
    Student &operator=(const Student &s)
    {
        if (this != &s)
        {
            // 先准备新资源，避免分配失败时破坏原对象
            char *temp = new char[strlen(s.name) + 1];
            strcpy(temp, s.name);

            delete[] name;
            name = temp;
            num = s.num;
        }

        return *this;
    }

    void show() const
    {
        cout << num << " " << name << endl;
    }

    ~Student()
    {
        delete[] name;
    }
};

int main()
{
    Student s1(1, "Alice");
    Student s2(s1);       // 深拷贝构造

    Student s3(2, "Bob");
    s3 = s1;              // 深拷贝赋值

    s1.show();
    s2.show();
    s3.show();
}
~~~

预期输出：

~~~text
1 Alice
1 Alice
1 Alice
~~~

此示例假设传入有效、以空字符结尾的 C 字符串，且每个 Student 对象的 name 都由构造函数成功分配。完整资源管理类还应考虑移动操作等特殊成员函数。

### 59.4 浅拷贝与深拷贝对比

| 对比 | 浅拷贝 | 深拷贝 |
|---|---|---|
| 普通成员 | 复制值 | 复制值 |
| 裸指针成员 | 复制地址 | 为独立拥有的资源重新分配并复制内容 |
| 资源关系 | 可能共享同一资源 | 各自管理独立资源 |
| 修改资源内容 | 可能相互影响 | 通常互不影响 |
| 重复释放风险 | 错误共享所有权时存在 | 正确实现后可避免 |

### 59.5 现代 C++ 的做法

如果可以，优先使用 std::string、std::vector、智能指针等管理资源的类型，而不是手动管理裸指针。它们已经实现相应的拷贝、移动和析构语义。

### 59.6 面试标准回答

浅拷贝对成员逐个复制，裸指针成员只复制地址，因此多个对象可能指向同一块动态内存，错误管理所有权时会产生悬空指针或重复释放。深拷贝则为需要独立拥有的资源重新分配内存并复制数据，使对象分别管理自己的资源。

核心记忆：浅拷贝复制地址，深拷贝复制独立资源；资源管理类还要正确实现拷贝赋值。

---

## 第60题：成员初始化列表，为什么使用它会快一些？

对应 PDF 第62—63页。

C++ 可以在构造函数体内给成员赋值，也可以通过成员初始化列表直接初始化成员。

### 60.1 两种写法

构造函数体内赋值：

~~~cpp
class MyClass
{
private:
    int m_a;
    int m_b;

public:
    MyClass(int a, int b)
    {
        m_a = a;
        m_b = b;
    }
};
~~~

成员初始化列表：

~~~cpp
class MyClass
{
private:
    int m_a;
    int m_b;

public:
    MyClass(int a, int b) : m_a(a), m_b(b) {}
};
~~~

### 60.2 为什么初始化列表可能更高效？

对于基本类型 int、double 等，二者通常没有明显性能差异。

对于类类型成员，区别更明显：

~~~cpp
#include <iostream>
using namespace std;

class A
{
public:
    A() { cout << "默认构造" << endl; }

    A(const A &) { cout << "拷贝构造" << endl; }

    A &operator=(const A &)
    {
        cout << "拷贝赋值" << endl;
        return *this;
    }
};

class B
{
private:
    A obj;

public:
    B(const A &a)
    {
        obj = a;
    }
};
~~~

创建 B 对象时，obj 先默认构造，然后进入 B 构造函数体执行拷贝赋值。

改为：

~~~cpp
class B
{
private:
    A obj;

public:
    B(const A &a) : obj(a) {}
};
~~~

obj 直接通过 A 的拷贝构造函数初始化，避免了默认构造后再赋值。

因此，PDF 所说的“成员初始化两次”应更准确地理解为：先进行一次默认初始化，再进行一次赋值；并不是对同一成员执行了两次初始化。

### 60.3 面试标准回答

成员初始化列表在进入构造函数体之前直接初始化成员。对于类类型成员，构造函数体内赋值通常需要先默认构造，再执行赋值；初始化列表则可以直接调用目标构造函数，避免额外操作。对于基本类型，两种写法通常没有明显性能差异。

核心记忆：初始化列表直接初始化，函数体内赋值是先初始化再赋值。

---

## 第61题：有哪些情况必须使用成员初始化列表？作用是什么？

对应 PDF 第63—64页。PDF 总结了四类典型情况。

### 61.1 初始化 const 成员

const 成员必须在初始化阶段获得初始值，不能等进入构造函数体后再赋值。

~~~cpp
class MyClass
{
private:
    const int const_member;

public:
    MyClass(int arg) : const_member(arg) {}
};
~~~

C++11 起也可以使用适当的类内默认成员初始化器，例如 const int value = 10;。

### 61.2 初始化引用成员

引用成员必须在初始化时绑定到有效对象。

~~~cpp
class MyClass
{
private:
    int &ref_member;

public:
    MyClass(int &arg) : ref_member(arg) {}
};
~~~

进入构造函数体后，引用已经绑定，不能再重新绑定其他对象。

### 61.3 调用基类的有参构造函数

~~~cpp
class MyBase
{
private:
    int base_member;

public:
    MyBase(int arg) : base_member(arg) {}
};

class MyClass : public MyBase
{
private:
    double class_member;

public:
    MyClass(int arg1, double arg2)
        : MyBase(arg1), class_member(arg2)
    {
    }
};
~~~

MyBase(arg1) 用于初始化基类子对象。若基类没有可用的默认构造函数，就必须显式指定合适的基类构造函数。

### 61.4 调用成员对象的有参构造函数

~~~cpp
class AnotherClass
{
public:
    AnotherClass(int arg) {}
};

class MyClass
{
private:
    AnotherClass class_member;

public:
    MyClass(int arg) : class_member(arg) {}
};
~~~

class_member 是类类型成员对象。若其没有默认构造函数，或需要传入指定参数，就必须在初始化阶段调用相应构造函数。

### 61.5 四种情况总结

| 情况 | 示例 |
|---|---|
| const 成员 | const_member(arg) |
| 引用成员 | ref_member(arg) |
| 基类有参构造 | MyBase(arg) |
| 成员对象有参构造 | class_member(arg) |

这些情况的共同点是：必须在成员或基类子对象的初始化阶段确定初始状态，不能在构造函数体中通过普通赋值替代。

### 61.6 面试标准回答

需要使用成员初始化列表的典型情况包括：初始化 const 成员、引用成员、调用基类的有参构造函数，以及调用没有默认构造函数或需要指定参数的成员对象构造函数。成员初始化列表还能直接初始化类类型成员，避免不必要的默认构造和赋值。

核心记忆：常量、引用、有参基类、有参成员对象。

---

## 第62题：this 指针的作用

对应 PDF 第64—65页。

this 指向当前调用普通非静态成员函数的对象。常见编译器将对象地址作为隐式参数传给成员函数。成员函数的代码不必为每个对象复制一份，通过 this 就能确定要访问哪个对象的成员。

### 62.1 this 从哪里来，指向谁？

~~~cpp
#include <iostream>
using namespace std;

class MyClass
{
private:
    int x_;

public:
    void setX(int x)
    {
        this->x_ = x;
    }

    void show() const
    {
        cout << this->x_ << endl;
    }
};

int main()
{
    MyClass a;
    MyClass b;

    a.setX(10);
    b.setX(20);

    a.show();
    b.show();
}
~~~

预期输出：

~~~text
10
20
~~~

a.setX(10) 可以近似理解为 setX(&a, 10)，b.setX(20) 可以近似理解为 setX(&b, 20)。这是解释隐式对象参数的伪代码，并非普通 C++ 成员函数的实际调用语法。

this 不是对象内部额外保存的一个普通数据成员，不要将 this 与虚函数表指针 vptr 混淆。

### 62.2 PDF 中的四种用途

**（1）访问当前对象的成员变量**

~~~cpp
void setX(int x)
{
    this->x_ = x;
}
~~~

this->x_ 是当前对象的成员，x 是传入的参数。如果没有名称冲突，直接写 x_ = x 即可。

**（2）调用当前对象的其他成员函数**

~~~cpp
class MyClass
{
public:
    void foo()
    {
        this->bar();
    }

    void bar()
    {
        // 具体功能
    }
};
~~~

这里 this->bar() 与直接写 bar() 具有相同含义。

**（3）返回当前对象的引用，实现链式调用**

~~~cpp
class MyClass
{
private:
    int x_ = 0;

public:
    MyClass &setX(int x)
    {
        this->x_ = x;
        return *this;
    }
};

int main()
{
    MyClass obj;
    obj.setX(10).setX(20).setX(30);
}
~~~

this 是当前对象的指针，*this 是当前对象的左值表达式。当函数返回类型为 MyClass& 时，return *this 返回当前对象的引用，并不创建新的对象。三次 setX 都在操作同一个 obj，最终 x_ 为30。

若函数返回类型是 MyClass*，则可以 return this；如果返回类型是 MyClass，则 return *this 通常会按值返回对象，而不是返回引用。

与第55题相联系：拷贝赋值运算符通常返回 A& 并执行 return *this，从而支持 a = b = c；this != &other 用来判断是否为自赋值。

**（4）区分同名参数、局部变量与成员变量**

~~~cpp
class MyClass
{
private:
    int x;

public:
    void setX(int x)
    {
        this->x = x;
    }
};
~~~

如果写成 x = x，左右两边都会解析为形参 x，不会修改成员变量。

PDF 的同名变量示例在 setX(int x) 的最外层函数体内再次声明 int x = 0，属于非法重声明。这里改用 this->x = x，直接展示名称隐藏的处理方式。

### 62.3 this 的类型与 const 成员函数

~~~cpp
class A
{
private:
    int x = 10;

public:
    void show()
    {
        // this 的类型为 A*
        this->x = 20;
    }

    int getX() const
    {
        // this 的类型为 const A*
        return this->x;
    }
};
~~~

| 成员函数 | this 的类型 |
|---|---|
| 普通非静态成员函数 | A* |
| const 成员函数 | const A* |

const 成员函数不能通过 this 修改普通非 mutable 成员。this 本身是不可赋值的指针表达式，不应将其类型误记为 A* const。

### 62.4 为什么静态成员函数没有 this？

~~~cpp
#include <iostream>
using namespace std;

class A
{
private:
    int x = 10;
    static int count;

public:
    void show()
    {
        cout << this->x << endl;
    }

    static void print()
    {
        cout << count << endl;
        // cout << this->x << endl; // 错误
    }
};

int A::count = 0;

int main()
{
    A::print();
    A a;
    a.show();
}
~~~

静态成员函数不依赖具体对象，因此没有隐式 this 指针。即使通过对象调用静态成员函数，也不会传递 this。它可以直接访问静态成员，但访问非静态成员需要显式提供对象、引用或指针。

| 对比 | 普通非静态成员函数 | 静态成员函数 |
|---|---|---|
| 隐式 this | 有 | 无 |
| 直接访问当前对象的非静态成员 | 可以 | 不可以 |
| 访问静态成员 | 可以 | 可以 |
| 调用方式 | 通过对象、引用或指针 | 通过类名，也可通过对象 |

以上讨论传统隐式对象参数成员函数；C++23 的显式对象成员函数属于另一种语法，不是本题重点。

### 62.5 面试标准回答

this 是普通非静态成员函数中的隐式对象指针，指向当前对象。它可以用来访问成员变量、调用成员函数、返回当前对象的引用以实现链式调用，以及区分同名成员和局部变量或形参。静态成员函数没有当前对象，因此没有 this。

核心记忆：this 指向当前对象，this-> 访问成员，return *this 配合引用返回类型支持链式调用，static 成员函数没有 this。

---

## 第63题：C++ 多态的底层实现原理

对应 PDF 第65—66页。重点是虚函数表、虚函数表指针和动态绑定，以及 vptr 的初始化时机。

### 63.1 vtable 与 vptr

| 名称 | 作用 |
|---|---|
| 虚函数表（vtable） | 保存虚函数入口以及可能的类型信息、偏移信息等 |
| 虚函数表指针（vptr） | 位于对象或相应的多态子对象中，指向当前使用的虚表 |
| 虚函数 | 支持动态分派的非静态成员函数 |

常见单继承实现中，同类型完整对象通常共享对应虚表，而各对象内部拥有相应的 vptr。不是每创建一个对象就新建一张虚表。

### 63.2 通过代码理解虚表

~~~cpp
#include <iostream>
using namespace std;

class A
{
public:
    virtual void fun1()
    {
        cout << "A::fun1" << endl;
    }

    virtual void fun2()
    {
        cout << "A::fun2" << endl;
    }
};

class B : public A
{
public:
    void fun1() override
    {
        cout << "B::fun1" << endl;
    }

    virtual void fun3()
    {
        cout << "B::fun3" << endl;
    }
};

int main()
{
    A a;
    B b;

    A *p = &a;
    p->fun1();
    p->fun2();

    p = &b;
    p->fun1();
    p->fun2();
}
~~~

预期输出：

~~~text
A::fun1
A::fun2
B::fun1
A::fun2
~~~

简化的虚表模型如下（省略 RTTI、偏移、调整入口等 ABI 细节）：

| 虚函数 | A 的虚表 | B 的虚表 |
|---|---|---|
| fun1 | A::fun1 | B::fun1 |
| fun2 | A::fun2 | A::fun2 |
| fun3 | 无 | B::fun3 |

B 重写 fun1，继承 fun2，并新增 fun3。在常见实现中，可以把派生类重写理解为派生类自己的虚表对应槽位记录派生类实现的入口。不会修改 A 自己的共享虚表。

~~~text
A 对象                 A 的虚表
+------+               +----------+
| vptr | ------------> | A::fun1  |
+------+               | A::fun2  |
                       +----------+

B 对象                 B 的虚表
+------+               +----------+
| vptr | ------------> | B::fun1  |
+------+               | A::fun2  |
                       | B::fun3  |
                       +----------+
~~~

### 63.3 通过基类指针调用虚函数的过程

以 A *p = &b; p->fun1(); 为例：

1. 编译阶段根据 p 的静态类型 A* 检查 A 中是否声明了 fun1，并确定相应的虚函数接口。
2. 常见实现中，在运行时通过 p 找到相应基类子对象中的 vptr。
3. 根据虚表槽位找到对应虚函数入口。
4. 调用 B::fun1，并传递对应的对象地址等参数（必要时进行 this 调整）。

可用以下伪代码辅助理解：

~~~cpp
// 伪代码，假设槽位0对应fun1，不是可直接编译的C++代码
p->vptr[0](p);
~~~

结合第62题，p 所表示的对象地址与成员函数隐式 this 参数有关。实际调用可能因 ABI 调整 this，也可能因编译器去虚化优化而变为直接调用。C++ 保证的是动态分派结果，而非必须逐次查表。

### 63.4 vptr 什么时候初始化？

结合第57题：

~~~cpp
B b;
~~~

在常见单继承实现中：

| 构造阶段 | vptr 对应的分派行为 |
|---|---|
| A 的构造阶段 | 使用 A 当前构造阶段的虚函数实现 |
| B 的构造阶段 | 使用 B 当前构造阶段的虚函数实现 |
| B 构造完成 | 正常通过 A* 或 A& 动态分派到 B 的最终重写函数 |

基类构造函数中针对正在构造的对象调用虚函数，不会分派到尚未构造的更深层派生类。析构过程中也存在对应的阶段限制。

vtable 通常由编译器生成，并经过链接、装载等处理；vptr 则由编译器生成的构造代码初始化。不是在每次执行构造函数时动态创建一张虚表。

### 63.5 派生类没有重写虚函数，会怎样？

~~~cpp
class B : public A
{
};
~~~

调用继承的虚函数时会执行 A 对应的实现。不过，B 不一定直接使用 A 的虚表。即使函数入口相同，B 通常仍可拥有自己的虚表和类型信息。

### 63.6 能否通过基类指针调用派生类独有的虚函数？

仍使用第63.2节中的 A、B：

~~~cpp
B b;
A *p = &b;

p->fun1();  // 正确
p->fun2();  // 正确
// p->fun3(); // 编译错误：A 中没有声明 fun3
~~~

B 的虚表中包含 fun3，并不代表 A* 可以访问 B 的全部成员。编译阶段仍按照静态类型查找接口。

核心区别：静态类型决定可访问的成员接口；动态类型决定虚函数的最终重写版本。

### 63.7 PDF 中需要纠正的表述

| PDF 描述 | 准确理解 |
|---|---|
| vptr 一定位于对象前四个字节 | 位置与大小由 ABI 决定；常见32位指针为4字节，64位为8字节 |
| 构造函数中创建虚表 | 虚表通常由编译器生成，构造过程主要初始化 vptr |
| 派生类没有重写时 vptr 指向基类虚表 | 派生类仍可能有自己的虚表及类型信息 |
| vptr 始终固定 | 构造、析构过程中可能切换对应分派状态 |

补充：多重继承和虚继承的对象布局比上述单继承模型复杂，可能包含多个 vptr、多个相关虚表及 this 调整。C++ 标准只规定动态分派的语义，不强制实现必须采用 vtable/vptr，也不规定它们的具体位置。

### 63.8 面试标准回答

C++ 的运行时多态通常通过虚函数表和虚函数表指针实现。编译器为多态类生成虚表，在对象构造过程中初始化 vptr。派生类重写虚函数时，其对应虚表槽位使用派生类实现的入口。通过基类指针或引用进行虚函数调用时，根据对象实际类型动态分派到最终重写版本。

核心记忆：编译链接阶段生成虚表，构造阶段初始化 vptr，正常运行时通过虚函数机制动态分派；静态类型决定接口，动态类型决定实现。

---

## 第64题：基类的虚函数表存放在内存的什么区域？

对应 PDF 第66—67页。重点区分 vtable、vptr 和虚函数代码的存储位置。

### 64.1 常见 Linux ELF 程序的内存区域

| 区域 | 常见内容 |
|---|---|
| 栈区（stack） | 普通局部对象、函数调用相关信息 |
| 堆及动态分配区域 | new、malloc 等申请的动态存储 |
| .bss | 零初始化等静态存储期数据 |
| .data | 有初始值的可写静态存储期数据 |
| .rodata | 只读常量数据 |
| .text | 可执行机器指令 |

实际进程映射及段、节布局由编译器、链接器、ABI 和加载器决定，不应将上述简化模型理解为固定的虚拟地址排列。

### 64.2 虚表为什么通常属于只读静态数据？

~~~cpp
#include <iostream>
using namespace std;

class A
{
public:
    virtual void fun1()
    {
        cout << "A::fun1" << endl;
    }

    virtual void fun2()
    {
        cout << "A::fun2" << endl;
    }
};

int main()
{
    A a;
    a.fun1();
}
~~~

虚表保存虚函数入口等数据，而不是整个函数体的机器指令。它通常由编译器生成，经过链接和装载处理，并由同类对象共享，因此不需要每次构造对象时在堆上动态申请。

PDF 给出的常见面试结论：

- vtable：通常位于只读数据区域，例如 .rodata。
- 虚函数机器指令：通常位于 .text 代码段。
- vptr：位于对应对象内部，其存储位置随对象而定。

实际 ELF 的具体节名需要结合生成的目标文件判断，详见第64.5节。

### 64.3 对象在栈、堆时，vptr 分别在哪里？

~~~cpp
class A
{
public:
    virtual void fun() {}
    int data = 0;
};

int main()
{
    A a;          // 普通局部对象，通常位于栈上
    A *p = new A; // 动态对象，通常位于堆或动态分配区域
    delete p;
}
~~~

在常见 ABI 下，a 的 vptr 是 a 对象的一部分，通常位于栈上；p 所指向对象的 vptr 是动态对象的一部分，通常位于动态分配区域。局部指针变量 p 自身与它所指向的对象是两个不同的存储对象。

~~~text
栈上的 A 对象 a              只读静态数据区域
+------+                      +----------------+
| vptr | -------------------> | A 的虚表       |
| data |                      | fun 对应入口   | ----> .text 中的 A::fun
+------+                      +----------------+
                                      ^
动态分配的 A 对象                     |
+------+                              |
| vptr | -----------------------------+
| data |
+------+
~~~

同类对象通常共享对应虚表，而不是每个对象内都保存完整的虚表。具有静态存储期的对象，其 vptr 也随对象放在对应存储区域。

### 64.4 虚函数表与虚函数代码的区别

| 对比 | vtable | 虚函数代码 | vptr |
|---|---|---|---|
| 内容 | 函数入口等静态数据 | 可执行机器指令 | 指向对应虚表的指针 |
| 常见位置 | .rodata 或重定位后只读的数据区域 | .text | 对象内部 |
| 是否每个对象都需要完整副本 | 通常不需要 | 不需要 | 对象拥有对应 vptr |

指针访问关系：对象中的 vptr → 虚函数表中的对应入口 → 虚函数代码。

### 64.5 Linux ELF 的补充说明

PDF 将虚表位置概括为 .rodata。实际使用 GCC/Clang 等工具链构建 ELF 时，也可能看到虚表位于 .data.rel.ro 等节。

原因是虚表包含可能需要重定位的地址信息。在启用相应 RELRO 保护并完成重定位后，这类数据区域通常会被设为只读。具体节名、重定位方式、运行时保护属性由工具链和链接配置决定，不能保证永远位于 .rodata。

C++ 标准并未规定 ELF 节、vtable 或 vptr 的具体实现方式。这里的结论针对常见 Linux C++ ABI。

### 64.6 面试标准回答

虚函数表通常属于程序的只读静态数据，可位于 .rodata 或 .data.rel.ro 等区域；虚函数本身的机器指令通常位于 .text。虚函数表指针 vptr 位于对象内部，随对象所处存储区域而定。同类型对象通常共享对应虚函数表，不会每次构造对象都在堆上创建一张新虚表。

核心记忆：vtable 是静态数据，虚函数是代码，vptr 在对象内。

### 64.7 内存映射的原理（追问：结合 Linux 驱动开发）

本节为第64题学习后的补充追问，不另占 PDF 原题号。PDF 第157页涉及共享内存、文件内存映射和内核动态映射，第160页介绍 ioremap()；以下结合 MMU、页表和嵌入式 Linux 应用场景进行扩展讲解。

#### 64.7.1 内存映射是什么？

内存映射的核心是建立虚拟地址与物理地址空间中的目标之间的映射关系，使程序能通过虚拟地址访问对应的物理内存或设备资源，而不是把数据复制一份到新的地址。

STM32 裸机开发中，通常可以通过外设寄存器的固定地址访问硬件。开启 MMU 的 Linux 系统中，CPU 的普通访存指令使用虚拟地址，由 MMU 完成地址转换和权限检查。

~~~text
STM32 裸机：CPU → 物理地址 → RAM / 外设寄存器

Linux（开启 MMU）：
CPU 发出虚拟地址
        |
        v
MMU（TLB / 页表查询及权限检查）
        |
        v
物理地址 → RAM / MMIO 外设
~~~

| 概念 | 英文 | 作用 |
|---|---|---|
| 虚拟地址 | Virtual Address | 程序使用的地址 |
| 物理地址 | Physical Address | 系统物理地址空间中的地址 |
| MMU | Memory Management Unit | 地址转换、访问权限检查 |
| 页表 | Page Table | 记录虚拟页到物理页的映射及权限等属性 |
| TLB | Translation Lookaside Buffer | 缓存近期使用的地址转换信息 |

#### 64.7.2 页表如何完成地址转换？

假设页大小为4 KiB（0x1000），下列地址仅用于演示。

| 虚拟页起始地址 | 物理页起始地址 |
|---|---|
| 0x40000000 | 0x80003000 |
| 0x40001000 | 0x80007000 |
| 0x40002000 | 0x80001000 |

连续的虚拟页可以对应不连续的物理页。

例如访问虚拟地址 0x40001234：

1. 对于32位地址、4 KiB 页的简化模型，虚拟页号为高20位，即 0x40001。
2. 页内偏移为低12位，即 0x234。
3. 通过页表找到对应物理页号 0x80007。
4. 物理页起始地址 0x80007000 加上相同的页内偏移 0x234，得到物理地址 0x80007234。

~~~text
虚拟地址 0x40001234
          |
          +--- 虚拟页号 0x40001 --- 页表/TLB ---> 物理页号 0x80007
          |
          +--- 页内偏移 0x234 ------------------------+
                                                       |
                                                       v
                                        物理地址 0x80007234
~~~

MMU 通常先查询 TLB，未命中时按体系结构规定进行页表查询。没有有效映射或权限不符合要求时，可能触发异常，由操作系统处理。合法的按需分页访问可以在缺页处理后继续执行；非法访问可能导致进程收到 SIGSEGV 等信号。

不同进程具有各自的用户虚拟地址空间，同样的虚拟地址可以映射到不同的物理页。这是内存隔离的重要基础。

#### 64.7.3 三种常见映射场景

| 方式 | 目的 |
|---|---|
| 普通虚拟内存映射 | 建立进程虚拟地址到物理页的关系，实现地址空间隔离等功能 |
| mmap() | 将文件、共享内存或设备缓冲区映射到用户虚拟地址空间 |
| ioremap() | 将 MMIO 等设备物理地址范围映射到内核虚拟地址空间 |

#### 64.7.4 Linux 驱动中的 ioremap()

在 i.MX6ULL 等嵌入式 Linux 系统中，GPIO 等外设有固定的物理寄存器地址。驱动需要将相应设备资源映射到内核虚拟地址空间，并通过适当的 MMIO 访问接口操作寄存器。

~~~text
驱动使用的内核虚拟地址 base
                |
                | ioremap() 建立映射
                v
外设物理地址范围（MMIO）
                |
                v
GPIO / UART 等控制器寄存器
~~~

示意代码如下。phys、size 和 offset 假设来自已经正确申请、验证的设备资源及寄存器定义；这里只展示访问流程，不应直接对未知寄存器执行写操作。

~~~c
#include <linux/io.h>
#include <linux/errno.h>

/* 驱动函数中的示意片段 */
void __iomem *base;
u32 value;

base = ioremap(phys, size);
if (!base)
    return -ENOMEM;

value = readl(base + offset);

/* 确认寄存器允许写入且值正确时，才使用：
 * writel(new_value, base + offset);
 */

iounmap(base);
~~~

| 接口 | 作用 |
|---|---|
| ioremap() | 建立设备物理地址到内核虚拟地址的映射 |
| readl() | 读取32位 MMIO 寄存器 |
| writel() | 写入32位 MMIO 寄存器 |
| iounmap() | 解除映射 |

ioremap 不会为设备寄存器新分配一份物理数据存储，也不会将寄存器内容复制到 RAM。它建立已有物理地址范围的访问映射，并设置相应内存属性；建立映射本身可能需要页表等管理资源。

实际 platform 驱动通常从设备树或 platform resource 获得寄存器范围，优先使用 devm_ioremap_resource() 等资源管理接口。不要将 ioremap 当作普通 RAM 分配接口。

#### 64.7.5 应用层的 mmap()

对于普通缓冲式文件 I/O，read() 通常将内核页缓存中的数据复制到用户缓冲区；mmap() 则可以把文件对应的页映射到用户地址空间，使应用像访问内存一样访问文件内容。

~~~text
read():
文件 → 内核页缓存 → 复制到用户缓冲区

mmap():
文件 → 内核页缓存对应的物理页
                    ^
                    | 页表映射
                    |
              用户虚拟地址
~~~

简单示例：假设 test.txt 为普通非空文件，读取第一个字符。

~~~c
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

int main(void)
{
    int fd = open("test.txt", O_RDONLY);
    if (fd < 0)
    {
        perror("open");
        return 1;
    }

    char *p = mmap(NULL, 4096, PROT_READ,
                   MAP_PRIVATE, fd, 0);
    if (p == MAP_FAILED)
    {
        perror("mmap");
        close(fd);
        return 1;
    }

    printf("%c\n", p[0]);

    munmap(p, 4096);
    close(fd);
    return 0;
}
~~~

通常 mmap() 先建立虚拟内存区域（VMA），页面可以在访问时通过缺页处理按需加载，并建立相应页表项。mmap 并不是调用时就必须读入整个文件，也不代表没有磁盘 I/O。

MAP_PRIVATE 的私有写入通常使用写时复制（COW），不会把私有修改直接共享到原文件。对于需要共享修改的场景，应根据需要选择 MAP_SHARED 等方式，并处理同步及持久化要求。

#### 64.7.6 共享内存的原理

不同进程的虚拟地址可以映射到同一物理页：

~~~text
进程 A 虚拟地址 0x40001000 ----+
                               +--> 同一共享物理页
进程 B 虚拟地址 0x60002000 ----+
~~~

双方读取和修改的是同一份共享数据，不需要在两个进程的缓冲区之间反复复制，因此适合传输大量数据。并发访问仍然需要适当的同步、互斥或原子操作，不能认为文件映射天然免于并发问题。

#### 64.7.7 结合 i.MX6ULL 音视频项目

以支持 V4L2 MMAP streaming I/O 的 OV5640 摄像头采集链路为例：

~~~text
OV5640 → CSI 控制器 → DMA → DDR 视频帧缓冲区
                                  |
                                  | V4L2 mmap 映射
                                  v
                           Qt / C++ 应用程序
~~~

驱动管理的视频缓冲区可以通过 V4L2 提供的 mmap 接口映射到用户地址空间。应用通常配合 VIDIOC_REQBUFS、VIDIOC_QUERYBUF、VIDIOC_QBUF、VIDIOC_DQBUF 等操作管理缓冲区。这样可以避免为应用访问帧而额外进行一次驱动缓冲区到用户缓冲区的数据复制。具体驱动支持的 I/O 方式、DMA 内存及同步机制应以实际实现为准。后续格式转换、显示等环节仍可能产生数据复制。

#### 64.7.8 面试标准回答

内存映射通过建立虚拟地址与物理地址空间中目标之间的映射关系，使 CPU 能通过虚拟地址访问对应物理内存或设备资源。Linux 维护页表，MMU 完成地址转换与访问权限检查，TLB 缓存地址转换结果。ioremap 用于内核访问设备 MMIO，mmap 用于用户空间映射文件、共享内存和设备缓冲区，适当使用可以减少不必要的数据复制。

核心记忆：内存映射是建立地址对应关系，不是复制数据。

---

## 第65题：什么是虚函数？

对应 PDF 第67页。虚函数是以 virtual 声明、或继承虚属性的非静态成员函数，允许派生类重写，从而实现运行时多态。

### 65.1 普通成员函数和虚函数的区别

先看没有 virtual 的情况：

~~~cpp
#include <iostream>
using namespace std;

class A
{
public:
    void fun()
    {
        cout << "A::fun" << endl;
    }
};

class B : public A
{
public:
    void fun()
    {
        cout << "B::fun" << endl;
    }
};

int main()
{
    B b;
    A *p = &b;
    p->fun();
    return 0;
}
~~~

预期输出：

~~~text
A::fun
~~~

p 的静态类型为 A*，实际指向 B 对象，但普通成员函数按静态类型进行函数选择，因此执行 A::fun。

将两个类修改为：

~~~cpp
class A
{
public:
    virtual void fun()
    {
        cout << "A::fun" << endl;
    }
};

class B : public A
{
public:
    void fun() override
    {
        cout << "B::fun" << endl;
    }
};
~~~

保持头文件、using 声明和 main 不变，预期输出：

~~~text
B::fun
~~~

A 中的 fun() 成为虚函数后，正常的虚函数调用根据实际对象类型选择最终重写版本，因此执行 B::fun。

| 对比 | 普通非虚成员函数 | 虚函数 |
|---|---|---|
| 声明 | 不具有虚属性 | virtual 或继承虚属性 |
| 绑定 | 静态绑定 | 支持动态绑定 |
| 函数选择依据 | 静态类型 | 正常虚调用时根据对象动态类型进行分派 |
| 派生类同名同参函数 | 隐藏基类成员 | 签名等满足要求时构成重写 |
| 运行时多态 | 不通过该函数实现 | 支持 |

第63题介绍了常见的 vptr/vtable 实现。编译器也可能在能确定最终调用目标时进行去虚化优化，直接调用对应函数；语言保证的是分派语义。

### 65.2 为什么要使用虚函数？

虽然可以直接使用具体派生类对象调用它自己的成员函数，但虚函数的重要作用是统一接口、调用不同实现。

以嵌入式 Linux 的 C++ 应用层设备管理为例：

~~~cpp
#include <iostream>
using namespace std;

class Device
{
public:
    virtual void read()
    {
        cout << "读取设备数据" << endl;
    }

    virtual ~Device() = default;
};

class AP3216C : public Device
{
public:
    void read() override
    {
        cout << "读取光照数据" << endl;
    }
};

class ICM20608 : public Device
{
public:
    void read() override
    {
        cout << "读取加速度数据" << endl;
    }
};

int main()
{
    AP3216C sensor1;
    ICM20608 sensor2;

    Device *devices[] = {&sensor1, &sensor2};

    for (int i = 0; i < 2; i++)
    {
        devices[i]->read();
    }

    return 0;
}
~~~

预期输出：

~~~text
读取光照数据
读取加速度数据
~~~

~~~text
                Device
           virtual void read()
               /      \
              /        \
         AP3216C      ICM20608
         read()       read()
         光照数据      加速度数据
~~~

应用层可以通过 Device* 统一调用不同传感器的 read() 实现。以后新增设备时，可以继承 Device 并实现相应接口，原有遍历调用逻辑可以保持不变。

该例仅用于说明 C++ 应用层的多态设计，不是实际 Linux 内核驱动源码，也没有进行真实硬件访问。

### 65.3 虚函数的注意事项

- 基类成员函数声明为 virtual 后，派生类的正确重写自动具有虚属性，不需要重复写 virtual。
- 推荐使用 override，由编译器检查是否真正构成重写。
- 普通虚函数不要求派生类必须重写；不重写时可以使用继承而来的实现。
- 基类指针和基类引用都可用于运行时多态。
- 静态类型决定可使用的接口，动态类型决定正常虚调用选择的最终重写版本。显式限定名调用等场景可能抑制动态分派，构造和析构期间也有特殊规则。

例如，仍使用第65.1节中的虚函数版本：

~~~cpp
B b;
A &ref = b;

ref.fun(); // B::fun
~~~

### 65.4 面试标准回答

虚函数是具有 virtual 属性的非静态成员函数，主要用于实现 C++ 的运行时多态。通过基类指针或引用进行正常虚函数调用时，根据对象的实际类型选择对应的最终重写实现。常见底层实现通过虚函数表和虚函数表指针完成动态分派。

核心记忆：virtual 支持动态绑定，统一接口，不同实现。

---

## 第66题：哪些函数不能是虚函数？

对应 PDF 第67页。原文列举构造函数、内联函数、静态函数、友元函数、普通函数。需要纠正其中“内联函数不能是虚函数”的说法，并区分非成员友元函数与其他类的虚成员函数。

| 函数类型 | 能否声明为虚函数 |
|---|---|
| 构造函数 | 不能 |
| 内联非静态成员函数 | 可以（满足其他 virtual 声明要求时） |
| 静态成员函数 | 不能 |
| 非成员友元函数 | 不能 |
| 普通非成员函数 | 不能 |
| 析构函数 | 可以 |
| 成员函数模板 | 不能 |

### 66.1 构造函数

~~~cpp
class A
{
public:
    virtual A() {} // 错误
};
~~~

构造函数负责初始化指定类型的对象，而虚函数支持根据对象的动态类型进行分派。执行 A *p = new B(); 时，已经明确创建 B 对象，无需以虚函数机制选择构造函数。构造过程中的虚调用另有规则，参见第57题。

析构函数可以是虚函数，例如 virtual ~A() {}。通过基类指针删除派生类对象时，通常需要基类具有可访问的虚析构函数，参见第56题。

### 66.2 内联成员函数可以是虚函数（PDF 纠错）

~~~cpp
#include <iostream>
using namespace std;

class A
{
public:
    inline virtual void fun()
    {
        cout << "A::fun" << endl;
    }
};

class B : public A
{
public:
    void fun() override
    {
        cout << "B::fun" << endl;
    }
};

int main()
{
    B b;
    A *p = &b;
    p->fun();
    return 0;
}
~~~

预期输出 B::fun。

inline 不要求编译器强制展开函数体。其语言层面的重要作用是允许符合 ODR 等规则的函数定义出现在多个翻译单元中；内联展开则属于编译器优化。virtual 负责虚调用的动态分派语义，两者并不冲突。普通情况下，类内定义的成员函数也可以隐式具有 inline 属性。

如果编译器能够确定最终调用目标，可以通过去虚化（Devirtualization）进行直接调用，甚至继续内联展开；无法确定时通常采用虚表机制。

### 66.3 静态成员函数

~~~cpp
class A
{
public:
    static virtual void fun() {} // 错误
};
~~~

静态成员函数不依赖具体对象，没有隐式 this 指针，可以通过 A::fun() 调用。虚函数动态分派需要对象的动态类型，因此 static 和 virtual 不能同时用于同一个成员函数。

### 66.4 非成员友元函数

~~~cpp
#include <iostream>
using namespace std;

class A
{
private:
    int data = 100;
    friend void show(A &a);
};

void show(A &a)
{
    cout << a.data << endl;
}
~~~

show 可以访问 A 的私有成员，但不是 A 的成员函数。友元关系仅授予访问权限，不会使非成员函数成为成员函数。因此 friend virtual void show(A &a); 是错误的。

严格地说，其他类已有的虚成员函数可以被授予友元权限；并非所有被声明为友元的函数都必然不是虚函数。

### 66.5 普通非成员函数

~~~cpp
virtual void fun() {} // 错误：非成员函数
~~~

普通非成员函数不参与类的虚函数重写。普通非静态成员函数则可以在满足要求时声明为 virtual。

### 66.6 成员函数模板（补充）

~~~cpp
class A
{
public:
    template<typename T>
    virtual void fun(T value) {} // 错误
};
~~~

C++ 不允许成员函数模板为虚函数。但是类模板中可以包含普通虚成员函数：

~~~cpp
template<typename T>
class A
{
public:
    virtual void fun(T value) {}
};
~~~

后者的 fun 本身不是成员函数模板，而是类模板实例中的普通成员函数。

### 66.7 面试标准回答

构造函数、静态成员函数、非成员函数（包括非成员友元函数）以及成员函数模板不能声明为虚函数。析构函数和符合条件的内联成员函数可以是虚函数。inline 不强制内联展开，与 virtual 的动态分派语义不冲突。

核心记忆：构造、静态、非成员、成员函数模板不能 virtual；内联和析构可以 virtual。

---

## 第67题：什么是纯虚函数，与虚函数的区别

对应 PDF 第67—68页。

纯虚函数（Pure Virtual Function）在虚函数声明中使用 = 0，主要用于规定接口。若一个类存在最终重写函数仍为纯虚函数的虚接口，该类为抽象类（Abstract Class），不能直接实例化。

### 67.1 普通虚函数与纯虚函数

~~~cpp
virtual void fun1()
{
    cout << "普通虚函数" << endl;
}

virtual void fun2() = 0;
~~~

普通虚函数可提供默认实现；纯虚函数要求具体派生类满足相应接口。派生类可以直接继承普通虚函数，不必重写。

### 67.2 PDF 示例

基于原文 Base 和 Son 示例，补充 delete b，以正确释放动态分配的对象。

~~~cpp
#include <iostream>
using namespace std;

class Base
{
public:
    virtual void fun1()
    {
        cout << "普通虚函数" << endl;
    }

    virtual void fun2() = 0;

    virtual ~Base() {}
};

class Son : public Base
{
public:
    void fun2() override
    {
        cout << "子类实现的纯虚函数" << endl;
    }
};

int main()
{
    Base *b = new Son;
    b->fun1();
    b->fun2();
    delete b;
    return 0;
}
~~~

预期输出：

~~~text
普通虚函数
子类实现的纯虚函数
~~~

Son 继承 Base::fun1，并提供 Son::fun2，因而成为可以实例化的具体类。Base 不能直接实例化，但可以声明指针或引用。

~~~cpp
// Base b;             // 错误
// Base *p = new Base; // 错误

Son s;
Base *p = &s;
Base &ref = s;

p->fun2();
ref.fun2();
~~~

如果 Son 没有为 fun2 提供或继承非纯的最终重写实现，则 Son 仍为抽象类，可以继续被其他类继承，但不能直接创建 Son 对象。

### 67.3 纯虚函数与虚函数表（PDF 纠错）

~~~text
Base 虚表（概念模型）         Son 虚表（概念模型）
+-------------------+        +-------------------+
| Base::fun1        |        | Base::fun1        |
| fun2 的纯虚入口   |        | Son::fun2         |
+-------------------+        +-------------------+
~~~

示意省略虚析构函数及 ABI 相关的其他表项。

PDF 将纯虚函数对应虚表项描述为 0，这不是 C++ 的保证。= 0 是纯虚函数声明语法，不是向虚表指针赋值为零。GCC/Clang 常见的 Itanium C++ ABI 实现中，纯虚表项可能指向 __cxa_pure_virtual 等处理函数。具体表项取决于实现。

### 67.4 纯虚接口的实际用途

以 C++ 应用层设备管理为例：

~~~cpp
class Device
{
public:
    virtual void open() = 0;
    virtual void read() = 0;
    virtual void close() = 0;
    virtual ~Device() = default;
};

class AP3216C : public Device
{
public:
    void open() override
    {
        // 打开设备文件
    }

    void read() override
    {
        // 读取光照数据
    }

    void close() override
    {
        // 关闭设备文件
    }
};
~~~

Device 定义统一的接口，AP3216C、ICM20608、DHT11 等具体设备类提供各自的实现。应用层可通过基类指针或引用统一操作具体设备。这是接口抽象示例，不是实际内核驱动，也没有执行真实设备访问。

### 67.5 纯虚函数可以有函数体吗？（追问及 PDF 纠错）

纯虚函数可以在类外提供定义：

~~~cpp
#include <iostream>
using namespace std;

class A
{
public:
    virtual void fun() = 0;
};

void A::fun()
{
    cout << "A::fun" << endl;
}

class B : public A
{
public:
    void fun() override
    {
        A::fun(); // 显式限定名调用纯虚函数的定义
    }
};
~~~

即使提供了 A::fun 的定义，A 仍为抽象类。具体派生类仍需具有非纯的最终重写实现。

纯虚析构函数需要提供定义，因为析构派生类时还要析构基类子对象。

~~~cpp
class A
{
public:
    virtual ~A() = 0;
};

A::~A() {}
~~~

因此，不能将纯虚函数概括为绝对没有函数体。

### 67.6 对比及面试标准回答

| 对比 | 普通虚函数 | 纯虚函数 |
|---|---|---|
| 声明 | virtual void fun(); | virtual void fun() = 0; |
| 动态多态 | 支持 | 支持 |
| 函数定义 | 可以提供 | 可以在类外提供 |
| 派生类实现要求 | 不必重写 | 具体派生类必须具有非纯的最终重写版本 |
| 是否直接导致类抽象 | 不会 | 最终重写仍为纯虚时会 |
| 用途 | 提供可重写的行为 | 规定必须满足的接口 |

虚函数支持运行时多态；普通虚函数可以提供默认实现，纯虚函数以 = 0 声明抽象接口。抽象类不能直接创建对象，但可以通过指针和引用使用其接口。

### 67.7 追问：同一类的不同对象，哪些成员独立，哪些共享？

同一个类的不同对象拥有独立的非静态数据成员，但不会为每个对象复制一份完整的成员函数代码。构造函数和析构函数代码也由同类型对象共享，只是每个对象分别执行自己的构造和析构过程。

~~~cpp
#include <iostream>
using namespace std;

class A
{
private:
    int data;

public:
    A(int x) : data(x) {}
    void show()
    {
        cout << this->data << endl;
    }
    ~A() {}
};

int main()
{
    A a(10);
    A b(20);

    a.show();
    b.show();
    return 0;
}
~~~

预期输出 10 和 20（各占一行）。a.show() 和 b.show() 调用相同的成员函数实现，隐式 this 分别指向 a 和 b，因此读到不同的数据成员。

| 内容 | 同类对象间的关系 |
|---|---|
| 非静态数据成员 | 各自独立 |
| 静态数据成员 | 通常每个类对应一份（非 thread_local 的情形） |
| 普通、静态、虚成员函数代码 | 共享函数实现 |
| 构造、析构函数代码 | 共享函数实现 |
| 虚函数表 vtable | 常见 ABI 下，同类型对象通常共享相应虚表 |
| 虚函数表指针 vptr | 对象各自具有相应指针存储空间（存在虚表机制时） |

有虚函数的示例：

~~~cpp
class A
{
private:
    int data;
    static int count;

public:
    A(int x) : data(x) {}
    virtual void show() {}
    virtual ~A() {}
};

int A::count = 0;

A a(10);
A b(20);
~~~

~~~text
a 对象                        b 对象
+----------+                 +----------+
| vptr     |---+       +-----| vptr     |
| data=10  |   |       |     | data=20  |
+----------+   v       v     +----------+
               A 的虚表
                   |
                   v
             虚函数代码

类的静态成员 count：独立于各对象，通常共享。
~~~

vptr 各自独立指的是指针存储位置独立，稳定的同类型对象对应指针的值通常相同。非静态指针成员自身独立，并不保证所指向的资源也独立，例如浅拷贝场景。

构造函数和析构函数“共享”指同一个函数实现，不意味着编译器必须只生成一份机器指令；内联优化、ABI 变体等可能改变实际代码布局。

### 67.8 追问：sizeof(A) 是否包括虚函数表指针？

先看没有虚函数的 A：

~~~cpp
class A
{
private:
    int data;

public:
    A() {}
    ~A() {}
    void fun1() {}
    void fun2() {}
    void fun3() {}
};
~~~

在 int 为4字节的常见平台上，sizeof(A) 通常为4。普通成员函数、非虚析构函数和构造函数不需要虚表机制，函数代码不作为数据存储在各对象内部。

将 fun1 改为 virtual void fun1() {} 后，常见 ABI 下对象增加 vptr。假设 int 为4字节，指针大小与对齐要求分别为4或8字节：

| 布局组成 | 常见32位 ABI（如 i.MX6ULL 的常见 ARM Linux ABI） | 常见64位 ABI |
|---|---:|---:|
| vptr | 4 B | 8 B |
| int data | 4 B | 4 B |
| 填充 | 0 B | 4 B |
| sizeof(A) | 8 B | 16 B |

~~~text
32位： [vptr 4B][data 4B]
64位： [vptr 8B][data 4B][padding 4B]
~~~

对于上述简单单继承或无继承类结构，再加入多个虚函数通常只增加虚表中的相应表项，不会给每个对象增加同样数量的 vptr。多重继承、虚继承和不同 ABI 的布局可能更复杂。

sizeof 的结果、vptr 位置与数量由具体实现和 ABI 决定，不是 C++ 语言固定规定。

### 67.9 追问：虚函数表里有没有非虚函数的入口地址？

~~~cpp
class A
{
public:
    A() {}
    void fun1() {}
    virtual void fun2() {}
    virtual void fun3() {}
    ~A() {}
};
~~~

| 函数 | 是否具有对应虚函数分派表项 |
|---|---|
| A() | 否 |
| fun1() | 否 |
| fun2() | 是 |
| fun3() | 是 |
| ~A()（非虚） | 否 |

普通非虚成员函数的调用目标由静态类型等编译期信息决定，不需要虚表分派。若析构函数声明为 virtual，则具有相应的虚表项（常见 ABI 中可能不止一个）。

~~~cpp
A a;
A *p = &a;
p->fun1();
p->fun2();
~~~

~~~text
非虚调用：p->fun1() → A::fun1

虚调用：p->fun2() → vptr → 虚表中的对应入口 → A::fun2
~~~

上述是概念性对比，编译器也可能对虚调用进行去虚化。实际虚表还可能包含 RTTI、偏移量、调整入口等 ABI 相关信息，并非仅仅由虚函数地址组成。

综合记忆：对象数据独立、静态数据共享、成员函数实现共享、虚表通常共享、vptr 通常随对象独立；普通非虚函数没有对应的虚分派表项。

---

## 第68题：常见容器性质总结？

对应 PDF 第68—69页。STL（Standard Template Library）容器按原文分为序列容器、容器适配器、有序关联容器、无序关联容器。重点是底层结构、复杂度、顺序及键唯一性。

### 68.1 序列容器

- vector：动态数组，通常使用连续内存，支持 O(1) 随机访问，尾部插入均摊 O(1)；容量不足时可能重新分配并移动或复制元素。vector<bool> 是特殊的空间优化版本，不适用普通元素连续地址的保证。
- list：双向链表。元素节点不要求连续；已知迭代器时插入、删除单个元素为 O(1)，定位节点可能需要 O(n)，不支持下标随机访问。
- deque：双端队列，常见实现为一个缓冲区指针控制结构与多个连续缓冲区。整体不保证连续，支持 O(1) 随机访问以及首尾高效插入、删除。

~~~text
vector: [10][20][30][40] [预留容量...]

list:   [10] <-> [20] <-> [30] <-> [40]

deque:  控制结构 → [缓冲区1] [缓冲区2] [缓冲区3]
~~~

| 操作 | vector | list | deque |
|---|---|---|---|
| 随机访问 | O(1) | 不支持，遍历定位 O(n) | O(1) |
| 头部插入 | O(n) | O(1) | O(1) |
| 尾部插入 | 均摊 O(1) | O(1) | O(1) |
| 中间单元素插入、删除 | O(n) | 已知位置 O(1) | O(n) |
| 整体连续存储 | 是（普通 vector<T>） | 不要求 | 不保证 |

### 68.2 容器适配器

适配器封装已有容器的接口，提供特定操作规则。

| 适配器 | 默认底层容器 | 取出规则 | 常用接口 |
|---|---|---|---|
| stack | deque | LIFO 后进先出 | push、pop、top |
| queue | deque | FIFO 先进先出 | push、pop、front、back |
| priority_queue | vector | 优先级最高的元素先出（默认最大元素） | push、pop、top |

priority_queue 通过堆算法管理底层容器，top 为 O(1)，push/pop 的堆调整通常为 O(log n)，底层容器的扩容等成本另计。

PDF 纠错：stack 可以使用 vector 作为底层容器，它支持 stack 需要的 back、push_back、pop_back。queue 则不能直接使用 vector，因为 vector 缺少 pop_front，而不只是原文所说的扩容开销。

~~~cpp
#include <stack>
#include <queue>
#include <vector>
#include <list>

std::stack<int, std::vector<int>> s; // 合法
std::queue<int, std::list<int>> q;   // 合法
~~~

### 68.3 有序关联容器

常见实现采用红黑树（Red-Black Tree）等自平衡搜索树，典型查找、普通插入复杂度为 O(log n)。C++ 标准规定行为和复杂度，不强制一定使用红黑树。

| 容器 | 存储内容 | 顺序 | 键能否重复 |
|---|---|---|---|
| set | 元素本身 | 有序 | 否 |
| multiset | 元素本身 | 有序 | 是 |
| map | Key-Value | 按 Key 排序 | 否 |
| multimap | Key-Value | 按 Key 排序 | 是 |

默认比较方式通常为从小到大。map 的 key 不重复，但 value 可以重复。

~~~cpp
#include <set>
#include <map>
#include <string>
#include <iostream>
using namespace std;

int main()
{
    set<int> s;
    s.insert(30);
    s.insert(10);
    s.insert(20);
    s.insert(10);

    for (int x : s)
        cout << x << " ";
    cout << endl;

    map<int, string> m;
    m[1] = "LED";
    m[2] = "AP3216C";
    m[3] = "ICM20608";

    cout << m[2] << endl;
    return 0;
}
~~~

预期输出：

~~~text
10 20 30
AP3216C
~~~

### 68.4 无序关联容器

哈希表（Hash Table）通过哈希函数确定桶，并处理冲突。平均查找复杂度 O(1)，最坏 O(n)。不保证按 key 大小排序。

| 容器 | 存储内容 | 顺序 | 键能否重复 |
|---|---|---|---|
| unordered_set | 元素 | 无序 | 否 |
| unordered_multiset | 元素 | 无序 | 是 |
| unordered_map | Key-Value | 无序 | 否 |
| unordered_multimap | Key-Value | 无序 | 是 |

简化的链式哈希示意：设桶数量为5，桶号为 key % 5，则 2、7、17 均对应桶2，通过冲突处理区分三个元素。实际 STL 的哈希函数、桶数量及冲突处理结构以具体实现为准。

### 68.5 map 与 unordered_map（面试重点）

| 对比 | map | unordered_map |
|---|---|---|
| 典型底层结构 | 红黑树 | 哈希表 |
| 查找 | O(log n) | 平均 O(1) |
| 最坏查找 | O(log n) | O(n) |
| Key 排序 | 有序 | 不保证顺序 |
| 范围查找 | 支持有序范围查询 | 不适合按键大小范围查询 |
| 常见场景 | 有序遍历、区间查询 | 快速键值查询 |

### 68.6 嵌入式 Linux C++ 应用层中的选择

| 场景 | 容器 |
|---|---|
| 保存连续采样数据 | vector |
| 已知位置、频繁增删节点 | list |
| 双端任务队列 | deque |
| 历史操作或撤销 | stack |
| 按到达顺序处理消息 | queue |
| 按优先级处理任务 | priority_queue |
| 按设备编号有序管理设备 | map |
| 快速查询设备状态 | unordered_map |
| 保存不重复设备编号 | set |

这些是 C++ 应用层用法。Linux 内核驱动一般使用内核提供的链表、红黑树、哈希表、环形缓冲区等机制，而不使用 C++ STL。

核心记忆：vector 动态数组，list 双向链表，deque 分段数组；stack/queue 默认 deque；priority_queue 默认 vector + 堆；map/set 系列通常为红黑树，unordered 系列为哈希表；multi 允许重复键，map 存储键值对，set 存储元素。

---

## 第69题：C++11有哪些新特性？

对应 PDF 第69页，按照原文十项逐一整理。

| 特性 | 主要作用 |
|---|---|
| 智能指针 | RAII 管理资源 |
| 右值引用 | 移动语义、完美转发 |
| Lambda | 匿名函数对象 |
| nullptr | 专门的空指针字面量 |
| auto | 类型推导 |
| static_assert | 编译期断言 |
| using | 类型别名、别名模板 |
| 范围 for | 简化遍历 |
| constexpr | 常量表达式求值 |
| 并发编程 | 线程、同步、原子操作 |

### 69.1 智能指针

参见第47题智能指针及手写 SharedPtr。

~~~cpp
#include <memory>

std::unique_ptr<int> p1(new int(10));
std::shared_ptr<int> p2 = std::make_shared<int>(20);
std::weak_ptr<int> p3 = p2;
~~~

unique_ptr 独占资源，shared_ptr 通过共享所有权管理资源生命周期，weak_ptr 不增加强引用计数，可用于打破循环所有权。std::make_unique 是 C++14 特性，不属于 C++11。

### 69.2 右值引用

~~~cpp
#include <string>
#include <utility>

int a = 10;
int &ref1 = a;
int &&ref2 = 20;

std::string s1 = "hello";
std::string s2 = std::move(s1);
~~~

std::move 只进行值类别转换，不直接转移资源。具体的移动构造或移动赋值才负责资源转移。详见第70题。

### 69.3 Lambda 表达式

~~~cpp
auto add = [](int a, int b)
{
    return a + b;
};

int x = 10;
auto fun = [&x]()
{
    x = 100;
};
fun();
~~~

捕获列表 [] 不捕获外部局部变量；[=] 默认按值捕获所需的局部变量；[&] 默认按引用捕获；[x]、[&x] 分别指定按值、按引用；[this] 捕获 this 指针。此处 fun() 修改原来的 x，结果为100。详见第71题。

### 69.4 nullptr

NULL 常见定义为整数零形式的宏，容易在重载中造成歧义或选择不期望的版本。nullptr 的类型为 std::nullptr_t。

~~~cpp
#include <iostream>
using namespace std;

void fun(int x)
{
    cout << "整数版本" << endl;
}

void fun(int *p)
{
    cout << "指针版本" << endl;
}

int main()
{
    fun(0);       // 整数版本
    fun(nullptr); // 指针版本
}
~~~

### 69.5 auto

~~~cpp
auto a = 10;    // int
auto b = 3.14;  // double
auto c = 'A';   // char
auto p = &a;    // int*

int x = 10;
auto v = x;    // int，副本
auto &r = x;   // int&，引用
~~~

普通按值 auto 推导一般去除顶层 const 和引用属性。需要保留引用时使用 auto& 等形式。

STL 迭代器常用 auto：

~~~cpp
// std::vector<int> v 已定义
auto it = v.begin();
// 代替 std::vector<int>::iterator it = v.begin();
~~~

### 69.6 static_assert

~~~cpp
static_assert(sizeof(int) == 4, "int must be 4 bytes");
~~~

用于编译期验证常量表达式条件，失败时编译报错。嵌入式开发中可用于检查类型、结构体大小等。注意结构体布局检查还涉及对齐、填充和字节序。

static_assert 与运行期 assert 不同，assert 在条件失败时通常终止程序，但定义 NDEBUG 时可以被禁用。

### 69.7 using 类型别名

~~~cpp
typedef unsigned int uint;
using uint = unsigned int;
~~~

以上两行展示等价的别名写法。using 可以方便地定义别名模板：

~~~cpp
#include <vector>

template<typename T>
using Vec = std::vector<T>;

Vec<int> v1;
Vec<double> v2;
~~~

### 69.8 范围 for

~~~cpp
#include <vector>
#include <iostream>
using namespace std;

vector<int> v = {10, 20, 30};

for (auto x : v)
    cout << x << endl;

for (auto &x : v)
    x += 10;

for (const auto &x : v)
    cout << x << endl;
~~~

对普通 vector<int>，auto x 复制元素，修改 x 不改变容器；auto& x 直接引用元素，修改后 v 为 {20, 30, 40}；const auto& x 可以避免复制并禁止通过该引用修改元素。某些代理引用容器（如 vector<bool>）的推导行为需要单独考虑。

### 69.9 constexpr

~~~cpp
constexpr int square(int x)
{
    return x * x;
}

constexpr int result = square(5); // 编译期常量表达式，值为25
~~~

constexpr 函数也可以运行期求值，例如从 cin 读取 x 后执行 int result = square(x);。constexpr 允许在满足条件时进行常量表达式求值，不保证每次调用都发生在编译期。

### 69.10 并发编程支持

~~~cpp
#include <iostream>
#include <thread>
using namespace std;

void task()
{
    cout << "子线程运行" << endl;
}

int main()
{
    thread t(task);
    t.join();
    return 0;
}
~~~

常见标准库并发设施：std::thread 管理线程，std::mutex 实现互斥，std::lock_guard 以 RAII 管理互斥锁，std::condition_variable 用于条件同步，std::atomic 提供原子操作。Linux 上使用 GCC 编译线程示例通常需要 -pthread。

### 69.11 其他常见 C++11 特性（补充）

override、final、= default、= delete、noexcept、enum class、列表初始化、类内成员初始化及 unordered_map 等无序关联容器。

面向嵌入式 Linux C++ 应用层，优先掌握智能指针、移动语义及 thread/mutex/atomic，其次熟练使用 Lambda、auto、范围 for、nullptr、constexpr、using 和 override。以上是学习建议，不是 PDF 的原始排序。

---

## 第70题：C++左值引用和右值引用

对应 PDF 第69—70页。C++11 引入右值引用以支持移动语义（Move Semantics）和完美转发（Perfect Forwarding），减少不必要的资源复制并保留传参的值类别。

### 70.1 左值和右值

~~~cpp
int a = 10;
int b = a + 20;
~~~

表达式 a、b 为左值，字面量 10、20 和 a + 20 为右值。

左值通常表示具有身份的对象，可以取地址；右值通常是临时结果或表示资源可被移动的表达式。能否取地址和能否作为赋值左操作数只是初学时的辅助判断，不是严格的值类别定义。const int a = 10; 中表达式 a 仍为左值，但不能赋值。

现代 C++ 中右值包含 prvalue 和 xvalue；并非所有函数返回表达式或字面量都是右值，例如返回左值引用的函数调用为左值。

### 70.2 左值引用和右值引用

~~~cpp
int a = 10;
int &b = a;
b = 20; // a 变为20

int &&r = 10;
r = 20; // 修改引用所绑定的临时 int 对象
~~~

左值引用 & 可以作为已有对象的别名；右值引用 && 可以绑定右值。两种引用都是引用而不是复制对象的操作。

### 70.3 PDF 绑定规则示例

~~~cpp
int getInt()
{
    return 5;
}

int main()
{
    int a = 10;
    int &b = a;
    // int &c = 10;        // 错误
    int &&d = 10;
    // int &&e = a;        // 错误
    const int &f = a;
    const int &g = 10;
    const int &&h = 10;
    const int &aa = h;
    // int &i = getInt();  // 错误
    int &&j = getInt();
    return 0;
}
~~~

以下表格针对同类型 int 对象的直接绑定：

| 引用类型 | 非 const 左值 | 非 const 右值 | const 左值 |
|---|---|---|---|
| int& | 可以 | 不可以 | 不可以 |
| const int& | 可以 | 可以 | 可以 |
| int&& | 不可以 | 可以 | 不可以 |
| const int&& | 不可以 | 可以 | 不可以 |

const 左值引用可绑定左值及右值，因此常用于传入对象且不复制、不修改：

~~~cpp
void show(const std::string &str)
{
    std::cout << str << std::endl;
}
~~~

### 70.4 右值引用的特点

1. 局部右值引用直接绑定某些临时对象时，可将该对象的生命周期延长到引用的生命周期结束。const 左值引用直接绑定也可以延长。不是所有引用传递都会继续延长生命周期，例如绑定到函数引用参数的临时对象通常在包含该调用的完整表达式结束时销毁。
2. 具名右值引用变量在普通表达式使用时是左值。这是声明类型与表达式值类别的区别。
3. T&& 在 T 由函数实参进行相应推导且满足转发引用条件时，可以绑定左值或右值。

~~~cpp
#include <utility>

int &&a = 10;
int &b = a;                // 合法，表达式 a 是左值
// int &&c = a;            // 错误
int &&c = std::move(a);    // 合法，将 a 转换为 xvalue
~~~

std::move(a) 在这里不会创建一个新的 int，也不会改变其值。a、b、c 引用的是同一个对象。

### 70.5 转发引用和引用折叠（补充）

~~~cpp
#include <iostream>
using namespace std;

template<typename T>
void fun(T &&t)
{
    cout << t << endl;
}

int main()
{
    int a = 10;
    fun(a);
    fun(20);
    return 0;
}
~~~

| 调用 | T 的推导结果 | 最终形参类型 |
|---|---|---|
| fun(a) | int& | int& |
| fun(20) | int | int&& |

引用折叠规则（类型组合示意，不是可直接书写的声明）：

| 组合 | 结果 |
|---|---|
| T& & | T& |
| T& && | T& |
| T&& & | T& |
| T&& && | T&& |

记忆：只要组合中有左值引用，就折叠成左值引用；只有两个右值引用才折叠为右值引用。

PDF 中对 fun(20) 的 t 为右值、fun(a) 的 t 为左值的描述需区分形参类型和表达式。两次调用内部的具名参数表达式 t 都是左值，但形参的声明类型分别为 int&&、int&。

### 70.6 移动语义

~~~cpp
#include <vector>
#include <utility>

std::vector<int> v1(1000000, 10);
std::vector<int> v2 = v1;            // 拷贝构造
// 对另一独立示例：
// std::vector<int> v2 = std::move(v1); // 移动构造
~~~

普通 vector 拷贝构造需要复制元素到独立缓冲区；普通移动构造可以接管原有缓冲区，避免逐个复制元素。移动后的 v1 保持有效，其状态除标准或类型另有保证外不应作不必要的假设。

std::move 只是转换值类别，使移动构造、移动赋值等有机会被选择，不保证发生资源转移。

### 70.7 完美转发

~~~cpp
#include <iostream>
#include <utility>
using namespace std;

void show(int &x)
{
    cout << "左值版本" << endl;
}

void show(int &&x)
{
    cout << "右值版本" << endl;
}

template<typename T>
void fun(T &&t)
{
    show(std::forward<T>(t));
}

int main()
{
    int a = 10;
    fun(a);
    fun(20);
    return 0;
}
~~~

预期输出：

~~~text
左值版本
右值版本
~~~

若改为 show(t);，两次都调用左值重载，因为具名参数表达式 t 为左值。std::forward<T>(t) 配合 T 的推导结果和引用折叠保留原实参的左值或右值属性。

| 对比 | std::move | std::forward |
|---|---|---|
| 作用 | 转换为相应的右值类别 | 按推导类型转发值类别 |
| 是否保留左值属性 | 不保留 | 可保留 |
| 主要用途 | 移动语义 | 完美转发 |

### 70.8 面试标准回答

左值引用使用 &，通常绑定左值；右值引用使用 &&，可以绑定右值。C++11 通过右值引用支持移动语义和完美转发，减少不必要的资源复制。具名右值引用变量本身作为表达式使用时是左值，std::move 进行值类别转换，std::forward 配合转发引用与引用折叠保留传参的值类别。

本节修正了 PDF 对右值、临时对象生命周期及模板形参值类别的过度概括，并补充了引用折叠和完美转发示例。

---

## 第71题：C++中的Lambda表达式？

对应 PDF 第70—71页。Lambda 表达式是 C++11 引入的匿名函数对象表达式，可在使用位置构造闭包对象，适用于 STL 算法、回调函数、多线程、Qt 信号与槽等。

### 71.1 基本语法

~~~cpp
auto add = [](int a, int b)
{
    return a + b;
};

// add(10, 20) 的结果为30
~~~

完整结构示意：

~~~text
[capture list](parameter list) -> return type { 函数体 }
~~~

| 部分 | 作用 |
|---|---|
| 捕获列表 [] | 捕获外部局部变量 |
| 参数列表 () | 接收调用时的参数 |
| -> 返回类型 | 指定返回类型，满足推导条件时可省略 |
| 函数体 | 实现调用行为 |

### 71.2 捕获方式

| 写法 | 含义 |
|---|---|
| [] | 不捕获外部局部变量 |
| [x] | 按值捕获 x |
| [&x] | 按引用捕获 x |
| [=] | 默认按值捕获所需的局部变量 |
| [&] | 默认按引用捕获所需的局部变量 |
| [x, &y] | x 按值、y 按引用 |
| [this] | 捕获当前对象的 this 指针 |

~~~cpp
#include <iostream>
using namespace std;

int main()
{
    int x = 10;

    auto byValue = [x]()
    {
        cout << x << endl;
    };

    auto byRef = [&x]()
    {
        cout << x << endl;
    };

    x = 20;
    byValue();
    byRef();
    return 0;
}
~~~

预期输出：

~~~text
10
20
~~~

按值捕获在闭包创建时保存相应副本，按引用捕获访问仍然存活的原变量。

### 71.3 PDF 示例

~~~cpp
#include <iostream>
using namespace std;

int main()
{
    int x = 5;
    int y = 10;

    auto sum = [x, &y]() -> int
    {
        return x + y;
    };

    cout << "Sum: " << sum() << endl; // Sum: 15

    x = 100;
    y = 200;

    cout << sum() << endl;            // 205
    return 0;
}
~~~

x 在创建闭包时保存了值5，y 则按引用捕获，第二次调用读取当前的200。

### 71.4 mutable

默认情况下，普通 Lambda 的调用运算符为 const，不能直接修改按值捕获的普通数据副本。mutable 允许修改自己的捕获副本，并不直接改变原始变量。

~~~cpp
int x = 10;

auto fun = [x]() mutable
{
    x = 20;
    std::cout << x << std::endl;
};

fun();
std::cout << x << std::endl;
~~~

预期输出 20 和 10（各占一行）。

如果需要修改原来的 x，可以通过 [&x] 捕获，并保证对象生命周期有效。

### 71.5 闭包对象与 operator()（补充）

~~~cpp
int x = 10;
auto fun = [x](int y)
{
    return x + y;
};

// fun(20) 的结果为30
~~~

概念上类似以下函数对象：

~~~cpp
class Lambda
{
private:
    int x;

public:
    Lambda(int value) : x(value) {}

    int operator()(int y) const
    {
        return x + y;
    }
};

// 使用方式：
// Lambda fun(10);
// fun(20); // 30
~~~

Lambda 表达式生成闭包对象，其类型由编译器确定。闭包类型通过函数调用运算符 operator() 支持类似函数的调用，按值捕获的数据作为闭包状态保存。这是行为模型，并非保证编译器生成上述源码或完全相同的布局。

### 71.6 实际应用

STL 自定义排序：

~~~cpp
#include <algorithm>
#include <vector>

std::vector<int> v = {30, 10, 50, 20};
std::sort(v.begin(), v.end(),
          [](int a, int b)
          {
              return a > b;
          });
// 结果：50 30 20 10
~~~

多线程执行函数：

~~~cpp
#include <thread>
#include <iostream>

int x = 10;
std::thread t([x]()
{
    std::cout << "子线程：" << x << std::endl;
});
t.join();
~~~

Qt 信号与槽（假设 button、label 已正确创建，并在相应对象的成员函数中连接）：

~~~cpp
connect(button, &QPushButton::clicked,
        this, [this]()
{
    label->setText("开始采集数据");
});
~~~

异步回调和多线程场景应注意引用捕获及 this 指针的生命周期，避免访问已经销毁的对象；线程间共享数据还需适当同步。

### 71.7 C++版本说明及面试标准回答

PDF 中提及的初始化捕获 [x = 42] 与使用 auto 作为 Lambda 参数类型的泛型 Lambda 属于 C++14，不属于 C++11。C++11 已支持常规值捕获、引用捕获、显式参数类型及满足 C++11 推导条件的返回类型省略。

Lambda 表达式是一种匿名函数对象表达式，由捕获列表、参数列表、返回类型与函数体组成。它可按值或引用捕获外部局部变量，生成闭包对象并通过 operator() 支持调用，常用于 STL、回调、多线程等。mutable 可允许修改按值捕获的副本。

---

> 学习进度：第51—71题（C++ 篇）全部完成，语言篇第01—71题全部学习并整理完成。下一题为第72题：ARM 有多少个寄存器？进入硬件相关篇，尚未学习。
