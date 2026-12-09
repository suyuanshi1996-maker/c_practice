#ifndef EXHEAD_H
#define EXHEAD_H

#include <iostream>
// <>一般表示系统包（标准库 / 编译器自带头文件）

// 在 .h 这一层，定义（声明）了一个函数叫 add
// 声明 = 中介/接口；真正实现写在对应的 .cpp 里
int add(int a, int b);
void day1_ex1();
void day1_ex2();
void day2_ex1();
void day2_ex2();
void day2_ex3();


#include <string> // c++提供的字符串库
#include <vector> // STL容器之一

// #define 定义一个别名PI 的值为3.14
// 宏定义,是一个全局的变量
#define PI 3.14
#define NUMCOUNT 9000;  //这里带了分号,所以在使用的时候,不需要再加分号

// extern 只是用来申明这是一个全局变量
// 在cpp中去赋初值
extern double GLOABNUM;

// static 静态变量
// 内存共享
static double STATICNUM = 10;

// 9000; 的别是NUMCOUNT





// 一脉相承，继承和迭代
// C的结构体——C++结构体——Java类——Python类
// 纯属性变量→属性+函数方法
// struct 结构体 一般出现在.h文件中
struct PersonStruct
{ 
    double height;
    double age;
    bool married;
    std::string name;
};

// 组合（嵌套成员对象）：StudentFromPerson 含有一个 PersonStruct 成员，并非继承
struct StudentFromPerson
{
    PersonStruct person;
    double score;
    // 默认成员初始化器：不显式赋值时取 "class 1"（std::string 默认即空串，写 = "" 是多余的）
    std::string class_num = "class 1";
};

// c++的结构体中可以放函数
// c++结构体和类有何区别?
// 公共区域：结构体所有属性和函数都是公共可访问的
// python 类：可以授权访问（私有)
// AI提示词 : 结构体中不允许放函数
struct PersonStructV2
{
    double height;
    double age;
    bool married;
    std::string name;
    void speak(std::string something){
        std::cout<<" 做事情要有高度，而且还有深度\n";
        std::cout<<name <<" 说了 "<<something<<"\n";
    }
    
};
struct StudentFromPersonV2{
    PersonStructV2 person;
    std::string hhhh;
};

#endif // EXHEAD_H