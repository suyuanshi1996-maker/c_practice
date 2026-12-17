#include "exhead.h"          // 引入练习头文件：含早期 day 系列函数声明
#include "classex.h"         // 引入面向对象头文件：含 PersonClass 等类声明
#include "classex_v2.h"      // 引入多态/模板头文件：含 BasePage、Box 等声明与模板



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



    // // ================================================================
    // // PersonClass 对象两种创建方式：栈区 vs 堆区
    // // ================================================================

    // // 方式一：栈区对象（局部变量）
    // // 声明即构造，作用域结束（main 返回）时自动析构，无需手动释放
    // PersonClass p1; //这是一个局部变量，存放在栈区
    // p1.name = "wahah——public"; // public 成员属性可直接通过 "." 赋值
    // p1.sport("羽毛球");          // public 成员函数通过 "." 调用（值对象）
    // p1.life();

    // // 方式二：堆区对象（new 出来的指针）
    // // new 返回指针存放在栈上，对象本身体在堆区，用 "->" 访问成员
    // // 堆区对象不会自动释放，必须手动 delete，否则内存泄漏
    // PersonClass* p2 = new PersonClass();
    // p2->name = "ptr指针";   // "->" 等价于 (*p2).name
    // p2->sport("乒乓球\n");   // "->" 等价于 (*p2).sport(..)

    // delete p2;    // 先释放堆内存，触发析构函数
    // p2 = nullptr; // 再置空，防止野指针（顺序：先 delete 后置空）


    // // 练习各种构造函数的使用
    // // ================================================================
    // // 1. 默认构造函数（无参）
    // //    栈区对象：声明时自动调用 PersonClassV2() 完成初始化
    // PersonClassV2 p2_1; // 此时，调PersonClassV2()

    // // 2. 有参构造函数 PersonClassV2(std::string name, double age)
    // //    传 2 个参数，把私有属性 _name/_age 赋值为传入的值
    // PersonClassV2 p2_2("wahaha_p2有参构造",18);
    // p2_2.life(); // 调用公共函数，展示对象行为

    // // 3. 参数化构造函数（初始化列表写法，3 个参数）
    // //    推荐写法：不用去 .cpp 里逐个赋值，直接初始化列表完成
    // PersonClassV2 p2_3("wahaha_p2参数化",18,190.0);
    // p2_3.life();
    // // 私有成员在类外不能直接访问（p2_3._name 会编译报错），必须通过 getter 读取
    // std::cout << "p2_3.name:" << p2_3.getName() << std::endl;
    // std::cout << "p2_3.age:" << p2_3.getAge() << std::endl;
    // std::cout << "p2_3.height:" << p2_3.getHeight() << std::endl;

    // // 4. 拷贝构造函数：用一个已存在的对象 p2_3 去初始化新对象 p2_4
    // //    【不推荐】易出现浅拷贝问题（如堆内存重复释放）
    // PersonClassV2 p2_4(p2_3);    std::cout<<"拷贝构造函数---------\n";
    // p2_4.life(); std::cout<<"---------拷贝构造函数\n";

    // // 5. new 创建堆区对象：返回指针，用 -> 访问成员函数
    // //    堆区对象不会自动释放，必须手动 delete，否则内存泄漏
    // PersonClassV2* p2_5 = new PersonClassV2("wahaha_p2",18,190.0);
    // p2_5->life();
    // delete p2_5;           // 先 delete，触发析构函数 ~PersonClassV2() 并释放堆内存
    // p2_5 = nullptr;        // 再置空，防止野指针（顺序：先 delete 后置空）
    // std::cout<<"\n";



    // // ============ 三种继承方式的实战验证 ============

    // // 公共继承：父类 public 成员在子类里仍是 public，实例化后可直接调用
    // Story s1;
    // s1.left();// 父类的 public 成员 -> 继承后仍是 public，能调 ✓
    // s1.head();// 父类的 public 成员 -> 同上 ✓
    // s1.content(); // 父类 public 成员，但 Story 重写了它 -> 实际打印"子类的内容"（见 .cpp）
    //               // 这也验证了"同名函数，实例化子类时调用子类版本"

    // s1.s_content(); // 子类新增的 public 方法 -> 对象可以直接调 ✓
    // std::cout<<"\n";


    // // 受保护继承：父类 public 成员已降级为 protected
    // Image i1;
    // i1.i_content(); // 只能通过子类自己的 public 方法去访问（方法体内类内调用，合法）
    // // i1.left(); // ❌ 父类的 public 已降级为 protected -> 实例化后不能直接调（编译报错）
    // // i1.head(); // ❌ 同上
    // // i1.content(); // ❌ 同上
    // std::cout<<"\n";

    // // 私有继承：父类 public/protected 全部降级为 private（最封闭）
    // Cat c1;
    // c1.c_content(); // 只能通过子类自己的 public 方法去访问
    // // c1.head(); // ❌ 父类成员已全部降级为 private -> 实例化后一个都调不了（编译报错）
    // // c1.left(); // ❌ 同上
    // // c1.content(); // ❌ 同上
    // std::cout<<"\n";

    pageExample1(); std::cout<<"\n";  // 模板类 Box 的使用
    pageExample2();     // 多态示例：基类引用分发到 Java 页面的重写实现
    pageExample3();     // 多态示例 + 模板函数 myMax 的使用

    return 0;           // 返回 0：程序正常结束
}