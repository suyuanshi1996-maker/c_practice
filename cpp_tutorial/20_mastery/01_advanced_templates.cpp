// ============================================================
// 01_advanced_templates.cpp —— CRTP、编译期计算、concepts、折叠表达式
// ============================================================
#include <iostream>
#include <array>
#include <string>
#include <type_traits>
#include <concepts>
#include <utility>

// ---------- 1. CRTP：静态多态，零虚函数开销 ----------
template <typename Derived>
class ShapeBase {
public:
    double area() const { return static_cast<const Derived*>(this)->area_impl(); }
    std::string name() const { return static_cast<const Derived*>(this)->name_impl(); }

    void describe() const
    {
        std::cout << "  " << name() << " 面积 = " << area() << "\n";
    }
};

class Square : public ShapeBase<Square> {
public:
    explicit Square(double s) : s_(s) {}
    double area_impl() const { return s_ * s_; }
    std::string name_impl() const { return "正方形（CRTP）"; }
private:
    double s_;
};

class Circle2 : public ShapeBase<Circle2> {
public:
    explicit Circle2(double r) : r_(r) {}
    double area_impl() const { return 3.14159265358979 * r_ * r_; }
    std::string name_impl() const { return "圆（CRTP）"; }
private:
    double r_;
};

// ---------- 2. 编译期计算：斐波那契 + 数组求和 ----------
template <int N>
struct Fib {
    static constexpr long long value = Fib<N - 1>::value + Fib<N - 2>::value;
};
template <> struct Fib<0> { static constexpr long long value = 0; };
template <> struct Fib<1> { static constexpr long long value = 1; };

// constexpr 函数版（更推荐，可读性好得多）
constexpr long long fib(int n) { return n < 2 ? n : fib(n - 1) + fib(n - 2); }

// 编译期求和整个数组
template <typename T, std::size_t N>
constexpr T array_sum(const std::array<T, N>& a)
{
    T s{};
    for (std::size_t i = 0; i < N; ++i) s += a[i];
    return s;
}

// ---------- 3. concepts 替代 SFINAE ----------
template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T>
constexpr T clamp_value(T v, T lo, T hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

// C++20 之前的写法对比（仅注释展示，不参与编译）
// template <typename T>
// typename std::enable_if<std::is_arithmetic<T>::value, T>::type
// clamp_old(T v, T lo, T hi);

// ---------- 4. 折叠表达式 ----------
template <typename... Args>
auto sum_all(Args... args) { return (args + ... + 0); }        // 二元右折叠，带初值

template <typename... Args>
void print_all(Args&&... args)
{
    ((std::cout << "  " << args << "\n"), ...);                // 逗号折叠：逐个执行
}

// ---------- 5. 类型萃取：编译期判断 ----------
template <typename T>
void inspect()
{
    std::cout << "  is_pointer=" << std::is_pointer_v<T>
              << " is_const=" << std::is_const_v<T>
              << " size=" << sizeof(T) << "\n";
}

int main()
{
    std::cout << "=== CRTP 静态多态 ===\n";
    Square sq(3.0);
    Circle2 ci(1.0);
    sq.describe();
    ci.describe();
    std::cout << "  sizeof(Square) = " << sizeof(Square) << "（没有 vptr，只是个 double + 填充）\n";

    std::cout << "\n=== 编译期计算 ===\n";
    static_assert(Fib<10>::value == 55, "模板元编程版");
    static_assert(fib(10) == 55, "constexpr 函数版");
    constexpr std::array<int, 5> arr{1, 2, 3, 4, 5};
    static_assert(array_sum(arr) == 15, "编译期求和");
    std::cout << "  Fib<20> = " << Fib<20>::value << "（编译期算好，运行时只是读常量）\n";
    std::cout << "  array_sum{1..5} = " << array_sum(arr) << "\n";

    std::cout << "\n=== concepts 约束 ===\n";
    std::cout << "  clamp_value(15, 0, 10) = " << clamp_value(15, 0, 10) << "\n";
    std::cout << "  clamp_value(-1.5, 0.0, 1.0) = " << clamp_value(-1.5, 0.0, 1.0) << "\n";
    // clamp_value(std::string("a"), ...) 编译期就被拒绝

    std::cout << "\n=== 折叠表达式 ===\n";
    std::cout << "  sum_all(1,2,3,4,5) = " << sum_all(1, 2, 3, 4, 5) << "\n";
    std::cout << "  sum_all(1.5, 2.5) = " << sum_all(1.5, 2.5) << "\n";
    print_all("折叠", 42, 3.14);

    std::cout << "\n=== 类型萃取 ===\n";
    inspect<int*>();
    inspect<const int>();
    inspect<double>();

    std::cout << "\n=== 什么时候值得这么写 ===\n"
              << "  ✅ 通用库/框架：一次写好，全项目复用（平摊编译成本划算）\n"
              << "  ✅ 性能热点：CRTP 去掉虚调用、编译期算掉常量\n"
              << "  ❌ 业务代码：直接写具体类型 + 虚函数，可读性优先\n";
    return 0;
}