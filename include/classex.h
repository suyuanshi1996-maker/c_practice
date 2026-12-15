/*
  c语言是没有类的。
  c++是有类的：引用类型、类（面向对象编程的鼻祖[成功者])
  
  1. 如何定义一个类
*/
#include <iostream>
// public、private、protected至少要1个
//         类中访问    继承     实例化
// public:  ok         ok         ok
// private: ok         ng         ng
// protect: ok         ok         ng
class PersonClass{
    public:
        // 公共的类型变量或者函数
        // 可以继承。实例化时，可以访问。类中访问
        // 成员属性
        std::string name;
        // AI: 一般说来不在.h中实现某个具体的函数的代码
        void sport(std::string something); //成员函数
        void life();

    private:
        // 私有的。只能在当前类中访问。不能继承，也不参实例化对象
        std::string bedroom;
        void 私有_子类和实例化都不可操作(std::string something);

    protected:
        // 受保护的。类中可访问。可以被继承。不能被实例化
        double money = 10.0;
        void 受保护_子类可以继承实例化不能(std::string something);
};

/*
class pyclass:
    def __init__(): //初始化
        pass

c++: 初始化==构造函数
 
1. 构造函数为public
2. 构造函数的名称必须与类名相同，无返回值

3. 析构函数
   对象释放时要执行的内容。代码的最后
   ~与类名相同();也没有参数
   也不能被调用。是自动执行。

   AI: 构建类的时候.h和.cpp分开
       构造函数严禁使用拷贝构造函数
       析构函数用于管理堆对象的释放

*/

/*
  PersonClassV2：面向对象实例练习
  一个类中至少有一套"构造 + 析构"，负责对象的"生"与"死"：
    1. 构造函数：对象创建时自动调用，用于初始化成员属性
    2. 析构函数：对象销毁时自动执行，用于释放堆资源

  构造函数规则：
    1. 构造函数必须是 public
    2. 名称与类名相同，无返回值
    3. 如果类里定义了构造函数，编译器就不再生成默认无参构造函数

  本类演示了 4 种构造函数：
    默认构造 / 有参构造 / 参数化(初始化列表)构造 / 拷贝构造
*/
class PersonClassV2{
    public:
        // 默认构造函数（无参）
        // 不写的话编译器会隐式生成一个；一旦自己写了任意构造函数，它就不存在了
        PersonClassV2();
        
        // 常用：有参构造函数
        // 通过外部传入的值去给私有属性赋值
        PersonClassV2(std::string name, double age);

        // 推荐：参数化构造函数（初始化列表写法）
        // 直接在 : 后面给 _name/_age/_height 初始化
        // 免去在 .cpp 中手动写 "属性 = 参数" 的赋值语句，效率更高
        PersonClassV2(
            std::string name, double age, double height):_name(name),_age(age),_height(height){};

        // 拷贝构造函数（拷贝构造）
        // 用一个已存在的对象去初始化另一个对象
        // 【不推荐使用】容易引发"浅拷贝"导致堆内存重复释放等问题
        PersonClassV2(PersonClassV2& siglePerson);

        // 析构函数：对象释放时自动执行，不能手动调用、无参数
        // 用于管理堆对象资源的释放（如 delete new 出来的成员）
        ~PersonClassV2();

        // 公共函数：类的对外行为接口，实例化后可调用
        void life();

    private:
        std::string _name;  // 私有属性：姓名
        double _age;        // 私有属性：年龄
        double _height;     // 私有属性：身高
        // private 成员只能在类内部访问，不能继承、不能通过实例化对象访问
};