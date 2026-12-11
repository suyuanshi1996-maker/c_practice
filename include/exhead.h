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
void day3_ex1();
void day3_ex2();
void day3_ex3();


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


// 结构体：创建新的数据类型
// 基本数据类型：int,float,double,char,bool,arrary(定长数组、不定长数组vector),std::string

// 写法	大白话	// 指针类型，什么叫指针？将a内存地址共享给指针变量 （共享地址）
// &a	a 住几号房？（取地址）	
// p	纸条上写的门牌号是几（指针本身的值）	
// *p	按纸条找过去，把东西拿出来/放进去（解引用）	“p 这张纸条上记的是 a 的地址”
// int a = 10;   先去计算机内存中申请一个地址0x00000001,这个地址存储的值是10
// a = 30        0x00000001 的内容为30  地址不变，但值发生了变化


// int *ptr_num = &a; “p 这张纸条上记的是 a 的地址”。把0x00000001地址赋给了ptr_num这个变量
// a        0x00000001
// ptr_num  0x00000001
// a = 40   0x00000001 内容赋40  所以 *ptr_num = 40
// *ptr_num = 50  a = 50 ，因为a的地址是0x00000001，所以*ptr_num = 50，a = 50


/* 0内存copy。性能高一些。 无论是何类型的指针，永远只占8个字节(64位系统) 4个字节(32位系统)
0x7fffffffd190      1    // 数组的 首位就代表这个数组的第一个元素，也是数组的地址

0x7fffffffd190+8    2     // 数组中第2个元素，每次增加8个字节，因为int类型占4个字节
0x7fffffffd190+8*2  3     // 数组中第3个元素，每次增加8个字节，因为int类型占4个字节
0x7fffffffd190+8*3  4
....

*/


// 二维数组
void day3_ex4();
void day3_ex5();
void day3_ex6();

// 二维指针
/*
arry
    1,2,3
    2,3,4

数组就是指针。
二维数组的首地址，是行的地址
1 -->
2
3
--
22
3
4

*/





#endif // 头文件保护结束：对应第 1 行的 #ifndef EXHEAD_H，防止本头文件被重复包含