// ============================================================
// 02_reference_const.cpp —— 引用 vs 指针；const 与指针的四种组合
// ============================================================
#include <iostream>
#include <string>

int main()
{
    // ---------- 1. 引用：必须初始化，之后永远是同一个对象 ----------
    int a = 1;
    int& ra = a;              // ra 就是 a 的别名
    ra = 2;
    std::cout << "a = " << a << "（通过引用改的）\n";

    int b = 99;
    ra = b;                   // 注意：这不是"改指向"，而是把 b 的值赋给 a
    std::cout << "ra = b 之后 a = " << a << "，b = " << b << "（a 被改成 99）\n";

    // 引用没有"空引用"，但可以有悬垂引用（比空指针更隐蔽）

    // ---------- 2. const 与指针的四种组合 ----------
    int x = 10;
    const int* p1 = &x;        // 指向常量的指针
    int* const p2 = &x;        // 常量指针
    const int* const p3 = &x;  // 两个都 const

    // *p1 = 1;   // ❌ 不能改数据
    p1 = nullptr; // ✅ 可以改指向

    *p2 = 2;      // ✅ 可以改数据
    // p2 = nullptr; // ❌ 不能改指向

    // *p3 = 3;   // ❌
    // p3 = nullptr; // ❌

    std::cout << "\nx = " << x << "（被 *p2 改成 2）\n";

    // ---------- 3. const 引用：最常见的只读大对象参数 ----------
    std::string big(1000, 'x');       // 1000 个字符
    const std::string& ref = big;     // 零拷贝，且不能改
    // ref += "y";  // ❌ 编译错误
    std::cout << "const 引用长度 = " << ref.size() << "（零拷贝）\n";

    // const 引用能绑定临时对象（因为临时对象生命周期被延长到引用作用域结束）
    const int& tmp = 1 + 2 + 3;
    std::cout << "const 引用绑临时量 = " << tmp << "\n";

    // 而普通引用不能绑临时量
    // int& bad = 1 + 2;   // ❌ 编译错误

    // ---------- 4. 引用做返回值：必须保证对象还活着 ----------
    // 正确：返回静态变量或成员
    static int counter = 0;
    auto get_counter = []() -> int& { return counter; };
    get_counter() = 5;
    std::cout << "\n通过引用返回值修改静态变量: counter = " << counter << "\n";

    // 错误示范：返回局部变量的引用 → 悬垂
    // int& bad() { int local = 1; return local; }

    // ---------- 5. 什么时候用指针而不是引用 ----------
    std::cout << "\n用指针的场景：\n"
              << "  1) 可能没有对象（空值语义）\n"
              << "  2) 需要改指向（遍历链表、数组）\n"
              << "  3) 与 C 接口交互\n";
    std::cout << "用引用的场景：\n"
              << "  1) 一定有对象，且不改指向\n"
              << "  2) 运算符重载（operator<< 等必须用引用）\n";
    return 0;
}