#include "exhead.h"
#include "classex.h"



// cmd : g++ main.cpp -o main.exe
// main 是消费者：看到 .h 的声明就可以调用 add()
int main(){
    // std::cout<<add(2, 3)<<"\n"; // 输出 5
    // day1_ex1();
    // day1_ex2();
    // day2_ex1();
    // day2_ex2();
    // day2_ex3();
    // day3_ex1();
    // day3_ex2();
    // day3_ex3(); 
    // day3_ex4();
    // day3_ex5();
    // day3_ex6(); 
    // day4_ex7();
    // day4_ex8();
    // get_loginIn();
    // day4_ref_ex1();
    // get_loginInV4();
    // day4_newex1();



    // ================================================================
    // PersonClass 对象两种创建方式：栈区 vs 堆区
    // ================================================================

    // 方式一：栈区对象（局部变量）
    // 声明即构造，作用域结束（main 返回）时自动析构，无需手动释放
    PersonClass p1; //这是一个局部变量，存放在栈区
    p1.name = "wahah——public"; // public 成员属性可直接通过 "." 赋值
    p1.sport("羽毛球");          // public 成员函数通过 "." 调用（值对象）
    p1.life();

    // 方式二：堆区对象（new 出来的指针）
    // new 返回指针存放在栈上，对象本身体在堆区，用 "->" 访问成员
    // 堆区对象不会自动释放，必须手动 delete，否则内存泄漏
    PersonClass* p2 = new PersonClass();
    p2->name = "ptr指针";   // "->" 等价于 (*p2).name
    p2->sport("乒乓球\n");   // "->" 等价于 (*p2).sport(..)

    delete p2;    // 触发析构函数释放堆内存
    p2 = nullptr; // 注意顺序：先置空了就找不到对象，无法释放了！（应改为先 delete 再置空）


    // 练习各种构造函数的使用
    // ================================================================
    // 1. 默认构造函数（无参）
    //    栈区对象：声明时自动调用 PersonClassV2() 完成初始化
    PersonClassV2 p2_1; // 此时，调PersonClassV2()

    // 2. 有参构造函数 PersonClassV2(std::string name, double age)
    //    传 2 个参数，把私有属性 _name/_age 赋值为传入的值
    PersonClassV2 p2_2("wahaha_p2",18);
    p2_2.life(); // 调用公共函数，展示对象行为

    // 3. 参数化构造函数（初始化列表写法，3 个参数）
    //    推荐写法：不用去 .cpp 里逐个赋值，直接初始化列表完成
    PersonClassV2 p2_3("wahaha_p2",18,190.0);
    p2_3.life();

    // 4. 拷贝构造函数：用一个已存在的对象 p2_3 去初始化新对象 p2_4
    //    【不推荐】易出现浅拷贝问题（如堆内存重复释放）
    PersonClassV2 p2_4(p2_3);
    p2_4.life();

    // 5. new 创建堆区对象：返回指针，用 -> 访问成员函数
    //    堆区对象不会自动释放，必须手动 delete，否则内存泄漏
    PersonClassV2* p2_5 = new PersonClassV2("wahaha_p2",18,190.0);
    p2_5->life();
    p2_5 = nullptr;        // 先把指针置空，防止野指针（注意：先置空后 delete 会导致无法释放，顺序应调整）
    delete p2_5;           // delete 触发析构函数 ~PersonClassV2()，释放堆内存






    return 0; // 成功
}