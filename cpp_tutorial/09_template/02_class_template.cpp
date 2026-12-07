// ============================================================
// 02_class_template.cpp —— 类模板、全特化、偏特化、成员模板
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

// ---------- 1. 类模板：自己实现一个定长栈 ----------
template <typename T, std::size_t N = 16>
class StaticStack {
public:
    void push(const T& v)
    {
        if (size_ >= N) throw std::overflow_error("栈满了");
        data_[size_++] = v;
    }

    T pop()
    {
        if (size_ == 0) throw std::underflow_error("栈空了");
        return data_[--size_];
    }

    const T& top() const
    {
        if (size_ == 0) throw std::underflow_error("栈空了");
        return data_[size_ - 1];
    }

    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }
    static constexpr std::size_t capacity() { return N; }

private:
    T data_[N]{};
    std::size_t size_ = 0;
};

// ---------- 2. 全特化：为特定类型换一套实现 ----------
template <typename T>
struct TypeInfo {
    static const char* name() { return "未知类型"; }
    static constexpr bool is_pointer = false;
};

template <>
struct TypeInfo<int> {                       // 全特化：T = int
    static const char* name() { return "int"; }
    static constexpr bool is_pointer = false;
};

template <>
struct TypeInfo<std::string> {
    static const char* name() { return "std::string"; }
    static constexpr bool is_pointer = false;
};

// ---------- 3. 偏特化：只对"指针"这一类 ----------
template <typename T>
struct TypeInfo<T*> {
    static const char* name() { return "指针"; }
    static constexpr bool is_pointer = true;
};

// ---------- 4. 成员模板：模板类里的模板函数 ----------
template <typename T>
class Wrapper {
public:
    explicit Wrapper(T v) : value_(std::move(v)) {}

    template <typename U>
    T convert() const { return static_cast<T>(value_); }      // 任意类型转成 T

    const T& get() const { return value_; }

private:
    T value_;
};

int main()
{
    std::cout << "=== 类模板 ===\n";
    StaticStack<int, 4> s;
    std::cout << "容量 = " << decltype(s)::capacity() << "\n";
    s.push(1); s.push(2); s.push(3);
    std::cout << "栈顶 = " << s.top() << "，大小 = " << s.size() << "\n";
    std::cout << "弹出: " << s.pop() << " " << s.pop() << "\n";

    std::cout << "\n=== 模板默认参数 + 元素类型为 string ===\n";
    StaticStack<std::string> ss;         // 用默认 N=16
    ss.push("hello");
    ss.push("template");
    std::cout << "栈顶 = " << ss.top() << "，容量 = " << decltype(ss)::capacity() << "\n";

    std::cout << "\n=== 异常边界 ===\n";
    try { StaticStack<int, 1> tiny; tiny.push(1); tiny.push(2); }
    catch (const std::exception& e) { std::cout << "  捕获: " << e.what() << "\n"; }

    std::cout << "\n=== 全特化 vs 偏特化 ===\n";
    std::cout << "  TypeInfo<int>::name()          = " << TypeInfo<int>::name() << "\n";
    std::cout << "  TypeInfo<std::string>::name()  = " << TypeInfo<std::string>::name() << "\n";
    std::cout << "  TypeInfo<double>::name()       = " << TypeInfo<double>::name() << "（用主模板）\n";
    std::cout << "  TypeInfo<int*>::name()         = " << TypeInfo<int*>::name() << "（偏特化）\n";
    std::cout << "  is_pointer: int=" << TypeInfo<int>::is_pointer
              << " int*=" << TypeInfo<int*>::is_pointer << "\n";

    std::cout << "\n=== 成员模板 ===\n";
    Wrapper<double> w(3.99);
    std::cout << "  存的是 double " << w.get()
              << "，convert<int>() = " << w.convert<int>() << "\n";
    return 0;
}