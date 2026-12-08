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

#endif // EXHEAD_H