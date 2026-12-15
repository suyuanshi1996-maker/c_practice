#include "classex.h"

// ================================================================
// PersonClass 类的函数实现（.cpp 负责"怎么做"，.h 只负责声明"有什么"）
// :: 表示，类下面的某个成员（作用域限定符）
// ================================================================

// 实现 PersonClass 的公共函数 life()：print 姓名 + "的生活"
void PersonClass::life(){
    std::cout<<name<<"的生活\n";

    // 类中可以访问：即使是被修饰为 private/protected 的成员，
    // 在类的成员函数内部都可以正常访问（private 只是禁止外部/实例化访问）
    私有_子类和实例化都不可操作("私有的");
    受保护_子类可以继承实例化不能("受保护");
    // this指针相当于python中的self，指向当前调用该函数的对象本身
    std::cout<< this->money<<"\n"; // money 是 protected 成员，类内可访问
}

// private 函数实现：只有类内部（或友元）才能调用，外部和子类都不行
void PersonClass::私有_子类和实例化都不可操作(std::string something){
    std::cout<<something<<"\n";
 }

// protected 函数实现：类内可访问，子类可继承，实例化对象不能直接调用
void PersonClass::受保护_子类可以继承实例化不能(std::string something){
    std::cout<<something<<"\n";
 }

// public 函数实现：外部可通过对象调用，如 p1.sport("羽毛球")
void PersonClass::sport(std::string something){
    std::cout<<something<<"\n";
}

// ================================================================
// PersonClassV2 类的函数实现
// ================================================================

// 默认构造函数（无参）：对象创建时自动调用
PersonClassV2::PersonClassV2(){
    std::cout<<"默认构造函数\n";
}

// 有参构造函数：接收姓名和年龄，给私有属性 _name/_age 赋值
PersonClassV2::PersonClassV2(std::string name, double age){
    _name = name;
    _age = age;

    std::cout<<"有参构造函数\n";
}

// 拷贝构造函数：用一个已存在的对象 siglePerson 去初始化一个新对象
// 注意：这里 _age 被 +1，演示拷贝时可以对成员做修改
PersonClassV2::PersonClassV2(PersonClassV2& siglePerson){
    this->_name = siglePerson._name;
    this->_age = siglePerson._age + 1;
    this->_height = siglePerson._height;
}

// 公共函数 life()：输出对象的三个私有属性
void PersonClassV2::life(){
    std::cout<<_name <<" "<< _age <<" " <<_height<<"\n";
}

// 析构函数：对象释放时（离开作用域 / delete）自动执行，不能手动调用
PersonClassV2::~PersonClassV2(){
    std::cout<<"对象释放时执行\n";
}