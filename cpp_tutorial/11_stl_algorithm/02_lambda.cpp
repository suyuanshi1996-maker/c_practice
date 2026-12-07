// ============================================================
// 02_lambda.cpp —— 捕获方式、生命周期陷阱、mutable、泛型 lambda
// ============================================================
#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>
#include <memory>
#include <string>

int main()
{
    int outside = 10;

    // ---------- 1. 三种捕获 ----------
    auto by_value = [outside] { return outside; };            // 拷贝一份
    auto by_ref   = [&outside] { return ++outside; };         // 引用
    auto all_val  = [=] { return outside; };                  // 全部按值
    auto all_ref  = [&] { return ++outside; };                // 全部按引用

    outside = 20;
    std::cout << "=== 捕获 ===\n";
    std::cout << "  按值捕获（捕获时是 10）: " << by_value() << "\n";     // 仍是 10
    std::cout << "  按引用捕获（实时值）    : " << by_ref()   << "\n";     // 21
    std::cout << "  全部按值                : " << all_val()  << "\n";
    std::cout << "  全部按引用              : " << all_ref()  << "\n";

    // ---------- 2. mutable：按值捕获也能改（改的是副本）----------
    int counter = 0;
    auto inc = [counter]() mutable { return ++counter; };
    std::cout << "\n=== mutable ===\n";
    std::cout << "  调用 3 次: " << inc() << " " << inc() << " " << inc() << "\n";
    std::cout << "  外部 counter 仍是 " << counter << "（改的是闭包内副本）\n";

    // ---------- 3. 生命周期陷阱：引用捕获 + 逃逸 ----------
    std::cout << "\n=== 生命周期陷阱 ===\n";
    std::function<int()> danger;
    {
        int local = 42;
        danger = [&local] { return local; };   // ❌ local 死后就是悬垂引用
        std::cout << "  块内调用: " << danger() << "（此时还安全）\n";
    }
    // std::cout << danger();   // ❌ 未定义行为，这里不执行
    std::cout << "  出了块再调用就是 UB，所以别让引用捕获的 lambda 逃逸\n";

    // 正确：按值捕获，或者用 shared_ptr 共享所有权
    std::function<int()> safe;
    {
        int local = 7;
        safe = [local] { return local; };       // 拷贝，安全
    }
    std::cout << "  按值捕获逃逸后仍安全: " << safe() << "\n";

    // ---------- 4. 初始化捕获（C++14）：把 unique_ptr 移进闭包 ----------
    auto ptr = std::make_unique<std::string>("我是被移动进闭包的");
    auto holder = [p = std::move(ptr)] { return *p; };   // unique_ptr 不能拷贝，只能移动
    std::cout << "\n=== 初始化捕获 ===\n  " << holder() << "\n";
    std::cout << "  移动后原 ptr 是否为空: " << (ptr == nullptr) << "\n";

    // ---------- 5. 泛型 lambda（C++14）----------
    auto twice = [](auto x) { return x + x; };
    std::cout << "\n=== 泛型 lambda ===\n";
    std::cout << "  twice(21)      = " << twice(21) << "\n";
    std::cout << "  twice(1.5)     = " << twice(1.5) << "\n";
    std::cout << "  twice(string)  = " << twice(std::string("ab")) << "\n";

    // ---------- 6. auto vs std::function 的开销 ----------
    std::cout << "\n=== 类型擦除的代价 ===\n";
    auto direct = [](int x) { return x * 2; };          // 具体类型，可内联
    std::function<int(int)> erased = direct;            // 类型擦除，多一次间接调用
    std::cout << "  direct(5)=" << direct(5) << "  erased(5)=" << erased(5) << "\n";
    std::cout << "  sizeof(direct lambda) ≈ 1 字节（无状态）\n";
    std::cout << "  sizeof(std::function)  = " << sizeof(erased) << " 字节\n";

    // ---------- 7. lambda 作为比较器/谓词，直接内联写最清晰 ----------
    std::vector<int> nums{3, 1, 4, 1, 5, 9, 2, 6};
    std::sort(nums.begin(), nums.end(), [](int a, int b) { return a > b; });
    std::cout << "\n降序: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << "\n";
    return 0;
}