#ifndef EXHEAD_H
#define EXHEAD_H

#include <iostream>
// <> 一般表示系统包（标准库 / 编译器自带的头文件）

// 在 .h 这一层，只做“声明”：告诉外面有一个叫 add 的函数，长这个样子
// 声明 = 菜单（中介/接口）；真正怎么算，在对应的 .cpp 里写
int add(int a, int b);

#endif // EXHEAD_H