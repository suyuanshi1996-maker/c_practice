// ============================================================
// 01_advanced_templates.cpp —— CRTP、编译期计算、concepts、折叠表达式
// ============================================================
#include <iostream>
#include <array>
#include <string>
#include <type_traits>
#include <concepts>
#include <utility>

// ---------- 1. CRTP：自己继承自己的一层模板，实现「静态多态」，没有虚函数开销 ----------
template <typename Derived>   // Derived 稍后会填成子类自己（比如 Square）
class ShapeBase {
public:
    // 把 this 转成子类指针再调用子类的 area_impl，编译时就定好调谁，不用查虚函数表
    double area() const { return static_cast<const Derived*>(this)->area_impl(); }
    std::string name() const { return static_cast<const Derived*>(this)->name_impl(); }

    void describe() const   // 通用输出，所有形状都能用
    {
        std::cout << "  " << name() << " 面积 = " << area() << "\n";
    }
};

class Square : public ShapeBase<Square> {   // 继承 ShapeBase<Square>：把自己作为参数传进去
public:
    explicit Square(double s) : s_(s) {}   // 存边长
    double area_impl() const { return s_ * s_; }   // 正方形面积 = 边长 × 边长
    std::string name_impl() const { return "正方形（CRTP）"; }
private:
    double s_;
};

class Circle2 : public ShapeBase<Circle2> {   // 圆也同理
public:
    explicit Circle2(double r) : r_(r) {}   // 存半径
    double area_impl() const { return 3.14159265358979 * r_ * r_; }   // 圆面积 = π r²
    std::string name_impl() const { return "圆（CRTP）"; }
private:
    double r_;
};

// ---------- 2. 编译期计算：让编译器在编译时就把结果算好 ----------
template <int N>
struct Fib {   // 递归模板：Fib<N> 的值 = 前两项之和
    static constexpr long long value = Fib<N - 1>::value + Fib<N - 2>::value;
};
template <> struct Fib<0> { static constexpr long long value = 0; };   // 出口 1：Fib(0)=0
template <> struct Fib<1> { static constexpr long long value = 1; };   // 出口 2：Fib(1)=1

// constexpr 函数版（更推荐，写法和普通函数一样，可读性好得多）
constexpr long long fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }

// 编译期对数组求和
template <typename T, std::size_t N>
constexpr T array_sum(const std::array<T, N>& a)
{
    T s{};   // 初始值 0
    for (std::size_t i = 0; i < N; ++i) s += a[i];   // 挨个累加
    return s;
}

// ---------- 3. concepts：给模板参数加「门槛」，不满足就不让用（取代旧版难写的 SFINAE）----------
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;   // 只有整数或小数类型才符合

template <Numeric T>   // 要求 T 必须是数字类型
constexpr T clamp_value(T v, T lo, T hi)   // 把 v 限制在 lo 和 hi 之间
{
    return v < lo ? lo : (v > hi ? hi : v);   // 太小取下界，太大取上界，否则原样返回
}

// C++20 之前的写法对比（仅注释展示，不参与编译）：要写一长串 enable_if 才能达到同样效果
// template <typename T>
// typename std::enable_if<std::is_arithmetic<T>::value, T>::type
// clamp_old(T v, T lo, T hi);

// ---------- 4. 折叠表达式：把一串参数用同一个运算符串起来（C++17）----------
template <typename... Args>
auto sum_all(Args... args) { return (args + ... + 0); }        // 把参数全加起来，0 是兜底初值

template <typename... Args>
void print_all(Args&&... args)
{
    ((std::cout << "  " << args << "\n"), ...);                // 逗号折叠：每个参数都输出一遍
}

// ---------- 5. 类型萃取：在编译期「打听」一个类型的属性 ----------
template <typename T>
void inspect()
{
    std::cout << "  is_pointer=" << std::is_pointer_v<T>   // 是不是指针
              << " is_const=" << std::is_const_v<T>        // 是不是 const
              << " size=" << sizeof(T) << "\n";            // 占几个字节
}

int main()
{
    std::cout << "=== CRTP 静态多态 ===\n";
    Square sq(3.0);   // 边长 3 的正方形
    Circle2 ci(1.0);   // 半径 1 的圆
    sq.describe();   // 看起来调的是基类方法，实际执行的是子类自己的算法
    ci.describe();
    // 没有虚函数就不用存虚函数表指针（输出里说的 vptr），对象只有一个 double 那么大
    std::cout << "  sizeof(Square) = " << sizeof(Square) << "（没有 vptr，只是个 double + 填充）\n";

    std::cout << "\n=== 编译期计算 ===\n";
    static_assert(Fib<10>::value == 55, "模板元编程版");   // 条件不成立就直接编译失败
    static_assert(fib(10) == 55, "constexpr 函数版");   // 编译时就能验证算得对不对
    constexpr std::array<int, 5> arr{1, 2, 3, 4, 5};   // 整个数组在编译期就定好
    static_assert(array_sum(arr) == 15, "编译期求和");   // 求和结果也在编译时验证过
    std::cout << "  Fib<20> = " << Fib<20>::value << "（编译期算好，运行时只是读常量）\n";
    std::cout << "  array_sum{1..5} = " << array_sum(arr) << "\n";

    std::cout << "\n=== concepts 约束 ===\n";
    // 15 超过上限 10，会被压成 10；-1.5 低于下限 0，会被提到 0
    std::cout << "  clamp_value(15, 0, 10) = " << clamp_value(15, 0, 10) << "\n";
    std::cout << "  clamp_value(-1.5, 0.0, 1.0) = " << clamp_value(-1.5, 0.0, 1.0) << "\n";
    // 如果传字符串，比如 clamp_value(std::string("a"), ...)，编译期就被拒绝

    std::cout << "\n=== 折叠表达式 ===\n";
    std::cout << "  sum_all(1,2,3,4,5) = " << sum_all(1, 2, 3, 4, 5) << "\n";
    std::cout << "  sum_all(1.5, 2.5) = " << sum_all(1.5, 2.5) << "\n";
    print_all("折叠", 42, 3.14);   // 一次传不同类型、不同个数的参数，全部打印

    std::cout << "\n=== 类型萃取 ===\n";
    inspect<int*>();   // 指针类型
    inspect<const int>();   // const 整数
    inspect<double>();   // 普通小数

    std::cout << "\n=== 什么时候值得这么写 ===\n"
              << "  ✅ 通用库/框架：一次写好，全项目复用（平摊编译成本划算）\n"
              << "  ✅ 性能热点：CRTP 去掉虚调用、编译期算掉常量\n"
              << "  ❌ 业务代码：直接写具体类型 + 虚函数，可读性优先\n";
    return 0;
}
