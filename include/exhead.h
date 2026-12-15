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
    bool is_married;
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
    bool is_married;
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

/*


指针就是地址。地址里面有可能还是一个指针。
优点：灵活、高效、性能好
缺点：指针的指向有可能随时发生变化

对于指向绑定问题，建议使用指针常量 （常量指针和指针常量，谁在前就控制谁不变）
int* const ptr_num = &绑定变量;
指针 常量  英文字和含义按顺序对应的，指针在前，则指针绑定地址不能变。

*/
void day4_ex7();
void day4_ex8();


/*
函数的定义：

返回值的类型  函数的名称(类型 形参，类型 形参,...){

    return 返回值[必须与返回值的类型相同]
}

void 表明函数返回值为null
*/
double get_money(double day, double how_much);

// 结构体，即可以做为返回值的类型，也可以做为形参
// 不支持python的多值返回。如果想多值返回，就只能用结构体。 std::命名空间
PersonStruct create_person(double age, std::string name, double height);

// c支持同名函数。专业词汇：重载函数，overload
// 重载函数：函数名相同，形参不同
// 重写函数：函数名相同，形参不同，但是返回值不同
// python如果有同名函数，是后者自动替换前者

// 条件：要么返回类型不同，要么形参类型或者数量不同

PersonStruct create_person( PersonStruct p1);


void create_person( PersonStruct p1,double money);


// 默认参数，只能放在最后。只在.h的地方赋初值。在.cpp时，不能再次赋值
double get_money(double day, double num, double dd = 100, double aa=10);

// 占位形参：有类型，但是无形参名。
void fun_占位形参(double a, int);

// 指针类型为形参
// 此时不能直接传值，需要传地址。指针做为形参，有可能指针就是返回值
void loginIn(std::string* user, std::string* pwd, std::string *msg); // V1：三个参数都可改写（会改原件）

// 用const来规避指针的值在子函数中被修改
// V2：user/pwd 只读，msg 仍可写回结果。const 防的是"函数内再改"，不是"还原"已改过的值。
void loginInV2(
    const std::string* user, // 常量指针，不能修改指针指向的值
    const std::string* pwd,  // 常量指针，不能修改指针指向的值
    std::string *msg); // 指针，可以修改指针指向的值

//推荐这种方法
// V3：值传递 + const，函数内操作的是副本，改不到原件，最安全。
void loginInV3(
    const std::string user, // 常量限制，不能修改常量的值
    const std::string pwd,  // 常量限制，不能修改常量的值
    std::string *msg); // 指针，可以修改指针指向的值

void get_loginIn();



/*
面试问题：指针与引用的区别?

1. 指向可改？ 指针可改，引用不可改。
2. 相同？ 引用本质是指针常量，指向地址不变。

在使用方来说，与指针完全相同：
引用没有加const时，该引用形参的内容有可能被改变
引用也有可能存储函数的返回值
*/

void day4_ref_ex1();

void loginInV4(
    std::string& user, 
    std::string& pwd, 
    std::string* msg);

// AI: c++尽量使用引用定义函数或者传参
void loginInV5(
    const std::string& user, 
    const std::string& pwd, 
    std::string& msg);

void get_loginInV4();

/*
关于函数的返回值：
1. 定义 返回类型 void/结构体/任意类型皆可
2. 在形参中（指针/引用.可以是任意类型的)
3. 如果不想在函数中被改变值，需要在形参这里加const关键字
4. 如果是指针形参，传参时必须是地址（而且是同类型)
5. 如果是引用形参，传参给变量名称即可
*/

/*
什么时候在堆区（动态内存）：
判断标准是「这块内存由谁分配、生命周期由谁管理」，
而不是「读文件」「是指针」这类动作或类型本身。

常见在堆区的内存：
1. new / new[] 申请的对象，必须配对 delete / delete[] 释放
   （指针变量本身可能在栈上，如 int* p 在栈上，p 指向的内存在堆上）
2. malloc / calloc / realloc 申请的 C 风格内存，用 free 释放
   - malloc 只分配原始内存、不调用构造函数；calloc 会清零
   - realloc 可能搬移内存，旧指针会失效
   - 不能与 new/delete 混用；free 后指针应置 nullptr
3. 标准库容器（ vector/string/map 等）和智能指针内部的动态缓冲区
   - 容器对象本身可能在栈上，但元素存储区通常在堆上，由容器自动管理
4. 读文件/读模型时自己动态申请的缓冲区（new/malloc/vector/string）
   - 若用栈上数组读文件，则仍在栈上；「读文件」本身不决定在堆区
   - 模型文件通常较大，一般用动态内存加载，所以会用到堆

常见误区：
- 指针本身不一定在堆上：指针变量通常在栈上，它指向的内存可能在栈/堆/全局区/常量区；
  只有 new/malloc 返回的指针才指向堆。
- C 版 OpenCV 的 IplImage* / CvMat* 需手动 cvReleaseImage/cvReleaseMat
  忘记释放会内存泄露；C++ 版 cv::Mat 靠引用计数自动释放，
  没有 clear() 成员函数，手动释放用 release()（一般不需要）。
- vector.clear() 不会泄露内存：它只析构元素、size 置 0，capacity 仍保留；
  要释放底层缓冲区用 shrink_to_fit() 或 std::vector<T>().swap(v)。
  但若 vector 存的是裸指针，clear() 不会 delete 指向的对象，才会导致泄露。
- 现代 C++ 优先用智能指针（unique_ptr/shared_ptr）管理堆内存，避免忘记释放。
*/

void day4_newex1();







#endif // 头文件保护结束：对应第 1 行的 #ifndef EXHEAD_H，防止本头文件被重复包含