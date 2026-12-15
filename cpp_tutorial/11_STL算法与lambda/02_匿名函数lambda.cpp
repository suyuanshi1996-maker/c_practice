// ============================================================
// 02_匿名函数lambda.cpp —— lambda（匿名小函数）：捕获方式、生命周期坑、mutable、泛型
// ============================================================
#include <iostream>    // 输入输出工具箱
#include <vector>      // 动态数组
#include <algorithm>   // 算法工具箱（下面用 sort）
#include <functional>  // std::function：能装任意函数的「万能盒子」
#include <memory>      // 智能指针
#include <string>      // 字符串

int main()
{
    int outside = 10;   // 外部变量，下面观察 lambda 怎么拿到它

    // ---------- 1. 捕获方式：决定 lambda 里怎么用外面的变量 ----------
    // 方括号 [] 里写的就是「要抓哪些外部变量」：不写 & 就是拷贝一份，写 & 就是共用同一个
    auto by_value = [outside] { return outside; };   // 按值抓：把当时的 10 复制一份进去
    auto by_ref   = [&outside] { return ++outside; };   // 按引用抓：直接操作外面那个 outside
    auto all_val  = [=] { return outside; };   // [=]：用到的外部变量全按值抓
    auto all_ref  = [&] { return ++outside; };   // [&]：用到的外部变量全按引用抓

    outside = 20;   // 改一下外部变量，看看两种抓法有什么区别
    std::cout << "=== 捕获 ===\n";
    std::cout << "  按值捕获（捕获时是 10）: " << by_value() << "\n";   // 仍是 10（抓的是拷贝）
    std::cout << "  按引用捕获（实时值）    : " << by_ref()   << "\n";   // 跟着变，再自增成 21
    std::cout << "  全部按值                : " << all_val()  << "\n";   // 也是旧的 10
    std::cout << "  全部按引用              : " << all_ref()  << "\n";   // 再自增成 22

    // ---------- 2. mutable：按值抓的变量也能在 lambda 里改（改的是副本） ----------
    int counter = 0;
    auto inc = [counter]() mutable { return ++counter; };   // mutable 允许修改抓进来的副本
    std::cout << "\n=== mutable ===\n";
    std::cout << "  调用 3 次: " << inc() << " " << inc() << " " << inc() << "\n";   // 输出 1 2 3
    // lambda 连同它抓进来的变量合称「闭包」；mutable 改的只是闭包里那份拷贝
    std::cout << "  外部 counter 仍是 " << counter << "（改的是闭包内副本）\n";

    // ---------- 3. 生命周期陷阱：按引用抓的 lambda 别逃出变量的作用域 ----------
    std::cout << "\n=== 生命周期陷阱 ===\n";
    std::function<int()> danger;   // 一个能存「无参数、返回 int 的函数」的盒子
    {
        int local = 42;   // 大括号里的变量，出了大括号就销毁了
        // ❌ local 出了大括号就没了，按引用抓的话 lambda 里就指着一块已经不存在的空间
        danger = [&local] { return local; };
        std::cout << "  块内调用: " << danger() << "（此时还安全）\n";
    }
    // std::cout << danger();   // ❌ 未定义行为，这里不执行
    std::cout << "  出了块再调用就是 UB，所以别让引用捕获的 lambda 逃逸\n";

    // 正确做法：改成按值抓（拷贝一份），或者用 shared_ptr 共享所有权
    std::function<int()> safe;
    {
        int local = 7;
        safe = [local] { return local; };   // 按值抓：先拷了一份，安全
    }
    std::cout << "  按值捕获逃逸后仍安全: " << safe() << "\n";

    // ---------- 4. 初始化捕获（C++14）：把只能移动的对象搬进 lambda ----------
    auto ptr = std::make_unique<std::string>("我是被移动进闭包的");
    // 方括号里可以直接给抓进来的变量起新名字 p，再用 move 把 ptr 搬进来
    auto holder = [p = std::move(ptr)] { return *p; };   // unique_ptr 不能拷贝，只能移动
    std::cout << "\n=== 初始化捕获 ===\n  " << holder() << "\n";
    std::cout << "  移动后原 ptr 是否为空: " << (ptr == nullptr) << "\n";   // 搬走了，原指针变空

    // ---------- 5. 泛型 lambda（C++14）：参数写 auto，什么类型都能接 ----------
    auto twice = [](auto x) { return x + x; };   // 传进来什么类型，x 就是什么类型
    std::cout << "\n=== 泛型 lambda ===\n";
    std::cout << "  twice(21)      = " << twice(21) << "\n";
    std::cout << "  twice(1.5)     = " << twice(1.5) << "\n";   // 小数也能算
    // 字符串加字符串就是拼起来，所以结果是 "abab"
    std::cout << "  twice(string)  = " << twice(std::string("ab")) << "\n";

    // ---------- 6. auto 和 std::function 哪个好：std::function 多一层开销 ----------
    std::cout << "\n=== 类型擦除的代价 ===\n";
    auto direct = [](int x) { return x * 2; };   // 用 auto 存：类型明确，编译器能直接优化
    // std::function 像「万能盒子」，但擦掉了具体类型，调用时多绕一层
    std::function<int(int)> erased = direct;
    std::cout << "  direct(5)=" << direct(5) << "  erased(5)=" << erased(5) << "\n";
    // 没抓任何外部变量的 lambda 是「无状态」的，大小约 1 字节
    std::cout << "  sizeof(direct lambda) ≈ 1 字节（无状态）\n";
    std::cout << "  sizeof(std::function)  = " << sizeof(erased) << " 字节\n";

    // ---------- 7. 把 lambda 直接写进算法当比较规则，最直观 ----------
    std::vector<int> nums{3, 1, 4, 1, 5, 9, 2, 6};
    // 第三个参数是「谁排前面」的规则：a > b 表示大的排前面，也就是降序
    std::sort(nums.begin(), nums.end(), [](int a, int b) { return a > b; });
    std::cout << "\n降序: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << "\n";
    return 0;
}
