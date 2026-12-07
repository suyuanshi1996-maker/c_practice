// ============================================================
// 01_ub_dangling.cpp —— UB 的典型场景（错误写法只写注释，不真跑）
// 编译建议（能抓到大部分问题）：
//   g++ -std=c++20 -g -fsanitize=address,undefined 01_ub_dangling.cpp -o ub && ./ub
// ============================================================
#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <limits>
#include <cmath>
#include <algorithm>

struct Demo {
    std::string name;
    explicit Demo(std::string n) : name(std::move(n))
    { std::cout << "  + Demo " << name << "\n"; }
    ~Demo() { std::cout << "  - Demo " << name << "\n"; }
};

// ---------- 1. 返回局部变量的引用 ----------
// const std::string& bad() { std::string s = "局部"; return s; }   // ❌ 悬垂引用

// 正确做法一：返回值（拷贝/移动，编译器会做 RVO）
std::string good_value() { return "返回值是安全的"; }
// 正确做法二：返回静态对象（生命周期到程序结束）
const std::string& good_static() { static std::string s = "静态对象也安全"; return s; }

int main()
{
    // ---------- 1. 有符号整数溢出是 UB ----------
    std::cout << "=== 整数溢出 ===\n";
    int big = std::numeric_limits<int>::max();
    std::cout << "  INT_MAX = " << big << "\n";
    // int overflow = big + 1;      // ❌ UB：开了 -O2 可能被优化成"永不发生"
    long long safe = static_cast<long long>(big) + 1;
    std::cout << "  用 long long 算: " << safe << "（正确）\n";
    unsigned u = 0;
    --u;
    std::cout << "  无符号 0-1 = " << u << "（定义良好，但是逻辑雷区）\n";

    // ---------- 2. 悬垂引用：生命周期演示 ----------
    std::cout << "\n=== 生命周期 ===\n";
    {
        Demo d("作用域内");
        std::cout << "  块内使用: " << d.name << "\n";
    }
    std::cout << "  出块后 d 已销毁，任何指向它的指针/引用都失效\n";

    std::cout << "  good_value() = " << good_value() << "\n";
    std::cout << "  good_static() = " << good_static() << "\n";

    // ---------- 3. 迭代器失效 ----------
    std::cout << "\n=== 迭代器失效 ===\n";
    {
        std::vector<int> v{1, 2, 3, 4, 5};
        std::cout << "  容量 " << v.capacity() << "，大小 " << v.size() << "\n";

        // ❌ 错误写法（注释掉，不真跑）：
        // auto it = v.begin();
        // v.push_back(6);          // 可能扩容 → it 失效
        // std::cout << *it;        // UB

        // ✅ 正确：需要指针稳定就先用 reserve 预留足够容量
        std::vector<int> w;
        w.reserve(10);
        auto it = w.begin();
        w.push_back(1);
        std::cout << "  reserve 后 push_back，迭代器仍有效? "
                  << (it == w.begin()) << "（地址未变）\n";
    }

    // ---------- 4. 删除元素时 erase 的返回值 ----------
    std::cout << "\n=== erase 的正确姿势 ===\n";
    {
        std::vector<int> v{1, 2, 3, 4, 5, 6};
        for (auto it = v.begin(); it != v.end(); ) {
            if (*it % 2 == 0) it = v.erase(it);    // ✅ erase 返回下一个有效位置
            else              ++it;
        }
        std::cout << "  删掉偶数后: ";
        for (int x : v) std::cout << x << " ";
        std::cout << "\n";
    }

    // ---------- 5. 数组退化 ----------
    std::cout << "\n=== 数组退化 ===\n";
    int arr[10] = {};
    std::cout << "  sizeof(arr)      = " << sizeof(arr) << "（40）\n";
    std::cout << "  sizeof(arr + 0)  = " << sizeof(arr + 0) << "（8，退化成指针）\n";
    std::cout << "  在函数形参里 int a[10] 等价于 int* a，sizeof 会变成指针大小\n";

    // ---------- 6. 浮点比较 ----------
    std::cout << "\n=== 浮点比较 ===\n";
    double a = 0.1 + 0.2;
    std::cout << "  0.1+0.2 == 0.3 ? " << (a == 0.3) << "\n";
    std::cout << "  0.1+0.2 = " << a << "（实际是 0.30000000000000004）\n";
    auto nearly_equal = [](double x, double y) {
        return std::abs(x - y) <= 1e-9 * std::max({1.0, std::abs(x), std::abs(y)});
    };
    std::cout << "  近似相等判断 = " << nearly_equal(a, 0.3) << "\n";

    // ---------- 7. delete 后再用 / 重复 delete ----------
    std::cout << "\n=== 指针释放 ===\n";
    {
        int* p = new int(42);
        delete p;
        p = nullptr;              // ✅ 立刻置空，重复 delete nullptr 是安全的
        delete p;                 // 安全
        std::cout << "  delete 后置 nullptr，再 delete 不会崩\n";
        // 如果不用裸指针，unique_ptr 根本不会给你这个机会
    }

    // ---------- 8. 悬垂的 this（成员函数返回成员引用给外部持有）----------
    std::cout << "\n=== 建议 ===\n"
              << "  1) 打开 -Wall -Wextra，把警告当错误看\n"
              << "  2) 用 ASan/UBSan 跑测试：-fsanitize=address,undefined\n"
              << "  3) 能用容器/智能指针就不要裸 new/delete\n"
              << "  4) 心存疑虑的指针访问，先问一句：它指向的对象还活着吗？\n";
    return 0;
}