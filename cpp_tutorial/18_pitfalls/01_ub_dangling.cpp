// ============================================================
// 01_ub_dangling.cpp —— 常见的致命错误现场：UB、悬垂指针、迭代器失效
// UB（未定义行为）= C++ 标准说「这种情况结果谁也不保证」，可能崩溃也可能乱出值
// 错误写法只放在注释里，不真的运行，免得程序直接挂掉
// 编译建议（能抓出大部分问题）：
//   g++ -std=c++20 -g -fsanitize=address,undefined 01_ub_dangling.cpp -o ub && ./ub
// ============================================================
#include <iostream>   // 屏幕输入输出
#include <vector>     // 可变长数组 std::vector
#include <string>     // 字符串
#include <memory>     // 智能指针
#include <limits>     // 查各种数字类型的最大值/最小值
#include <cmath>      // 数学函数，比如 abs 取绝对值
#include <algorithm>  // 常用算法，比如 max 求最大值

// 一个会打印「出生/死亡」的演示对象，用来观察它什么时候被销毁
struct Demo {
    std::string name;                                      // 对象名字
    explicit Demo(std::string n) : name(std::move(n))      // 创建对象时把名字搬进来
    { std::cout << "  + Demo " << name << "\n"; }          // 对象创建时打印 +
    ~Demo() { std::cout << "  - Demo " << name << "\n"; }  // 对象销毁时打印 -
};

// ---------- 1. 返回局部变量的引用（错误示范） ----------
// const std::string& bad() { std::string s = "局部"; return s; }   // ❌ 悬垂引用

// 正确做法一：直接返回值（会拷贝一份出去，编译器还会自动优化省掉拷贝）
std::string good_value() { return "返回值是安全的"; }
// 正确做法二：返回静态对象（static 变量一直活到程序结束）
const std::string& good_static() { static std::string s = "静态对象也安全"; return s; }

int main()
{
    // ---------- 1. 有符号整数溢出是 UB ----------
    std::cout << "=== 整数溢出 ===\n";
    int big = std::numeric_limits<int>::max();   // int 能表示的最大值
    std::cout << "  INT_MAX = " << big << "\n";
    // int overflow = big + 1;   // ❌ UB：开了 -O2 优化后，编译器可能默认「溢出永远不会发生」
    long long safe = static_cast<long long>(big) + 1;   // 换成更大的类型再算，就不会溢出
    std::cout << "  用 long long 算: " << safe << "（正确）\n";
    unsigned u = 0;   // 无符号整数（不能表示负数）
    --u;              // 0 再减 1，会绕回最大值
    std::cout << "  无符号 0-1 = " << u << "（定义良好，但是逻辑雷区）\n";

    // ---------- 2. 悬垂引用：对象死了，指针还在指 ----------
    std::cout << "\n=== 生命周期 ===\n";
    {
        Demo d("作用域内");   // 大括号里创建的对象，只活到这个大括号结束
        std::cout << "  块内使用: " << d.name << "\n";
    }   // 走到这里，d 自动销毁，析构函数打印 -
    std::cout << "  出块后 d 已销毁，任何指向它的指针/引用都失效\n";

    std::cout << "  good_value() = " << good_value() << "\n";
    std::cout << "  good_static() = " << good_static() << "\n";

    // ---------- 3. 迭代器失效 ----------
    std::cout << "\n=== 迭代器失效 ===\n";
    {
        std::vector<int> v{1, 2, 3, 4, 5};
        std::cout << "  容量 " << v.capacity() << "，大小 " << v.size() << "\n";

        // ❌ 错误写法（注释掉，不真跑）：
        // auto it = v.begin();      // it 可以理解成指向某个元素的「书签」
        // v.push_back(6);           // 追加元素可能触发扩容搬家 → 原来的书签失效
        // std::cout << *it;         // UB：书签已经作废了

        // ✅ 正确：想让书签一直有效，就先用 reserve 预留足够的空间
        std::vector<int> w;
        w.reserve(10);         // 提前留好能放 10 个元素的位置，后面添加不用搬家
        auto it = w.begin();   // 先拿到起点书签
        w.push_back(1);        // 追加 1，因为预留过，不会扩容
        std::cout << "  reserve 后 push_back，迭代器仍有效? "
                  << (it == w.begin()) << "（地址未变）\n";
    }

    // ---------- 4. 删除元素时 erase 的返回值 ----------
    std::cout << "\n=== erase 的正确姿势 ===\n";
    {
        std::vector<int> v{1, 2, 3, 4, 5, 6};
        for (auto it = v.begin(); it != v.end(); ) {   // 注意循环里没有 ++it
            if (*it % 2 == 0) it = v.erase(it);   // ✅ 删除后 erase 会返回下一个有效位置
            else              ++it;               // 不是偶数就正常往后走
        }
        std::cout << "  删掉偶数后: ";
        for (int x : v) std::cout << x << " ";   // 把剩下的元素依次打印出来
        std::cout << "\n";
    }

    // ---------- 5. 数组退化 ----------
    std::cout << "\n=== 数组退化 ===\n";
    int arr[10] = {};   // 10 个 int 的数组，全部初始化为 0
    std::cout << "  sizeof(arr)      = " << sizeof(arr) << "（40）\n";   // 10 个 int × 4 字节 = 40
    std::cout << "  sizeof(arr + 0)  = " << sizeof(arr + 0) << "（8，退化成指针）\n";
    // arr 一旦参与运算（比如 arr + 0），就「退化」成指向首元素的指针，sizeof 变成指针大小 8
    std::cout << "  在函数形参里 int a[10] 等价于 int* a，sizeof 会变成指针大小\n";

    // ---------- 6. 浮点比较：别直接用 == ----------
    std::cout << "\n=== 浮点比较 ===\n";
    double a = 0.1 + 0.2;
    std::cout << "  0.1+0.2 == 0.3 ? " << (a == 0.3) << "\n";   // 结果是 0（假），因为存的是近似值
    std::cout << "  0.1+0.2 = " << a << "（实际是 0.30000000000000004）\n";
    // 判断两个小数「差不多相等」：差的绝对值足够小就算相等
    auto nearly_equal = [](double x, double y) {
        return std::abs(x - y) <= 1e-9 * std::max({1.0, std::abs(x), std::abs(y)});
    };
    std::cout << "  近似相等判断 = " << nearly_equal(a, 0.3) << "\n";

    // ---------- 7. delete 后再用 / 重复 delete ----------
    std::cout << "\n=== 指针释放 ===\n";
    {
        int* p = new int(42);   // 在堆上申请一个 int，存值 42
        delete p;               // 释放这块内存
        p = nullptr;            // ✅ 立刻把指针置空；重复 delete 空指针是安全的
        delete p;               // 安全：对 nullptr 调 delete 什么也不会发生
        std::cout << "  delete 后置 nullptr，再 delete 不会崩\n";
        // 如果不用裸指针，unique_ptr 根本不会给你这个机会（它自己会安全释放）
    }

    // ---------- 8. 悬垂的 this：成员函数把内部数据的引用交给外面，对象死了引用还在 ----------
    // （比如成员函数返回指向自己成员的引用，对象销毁后外面还拿着那个引用，就成悬垂引用）
    std::cout << "\n=== 建议 ===\n"
              << "  1) 打开 -Wall -Wextra，把警告当错误看\n"
              << "  2) 用 ASan/UBSan 跑测试：-fsanitize=address,undefined\n"
              << "  3) 能用容器/智能指针就不要裸 new/delete\n"
              << "  4) 心存疑虑的指针访问，先问一句：它指向的对象还活着吗？\n";
    return 0;
}
