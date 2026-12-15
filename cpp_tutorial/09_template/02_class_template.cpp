// ============================================================
// 02_class_template.cpp —— 类模板：把「类型」当参数，一份类适配各种数据类型
// （顺带看全特化、偏特化和成员模板）
// ============================================================
#include <iostream>   // 输入输出工具箱，std::cout 在这里
#include <string>     // 字符串工具箱，std::string 在这里
#include <vector>     // 能自动变长的数组
#include <stdexcept>  // 各种标准异常，比如 overflow_error、underflow_error

// ---------- 1. 类模板：自己实现一个定长栈（先进后出，容量在编译时就定好）----------
template <typename T, std::size_t N = 16>   // T 是元素类型，N 是容量；不写 N 时默认 16
class StaticStack {
public:
    void push(const T& v)
    {
        if (size_ >= N) throw std::overflow_error("栈满了");   // 栈满了就报错
        data_[size_++] = v;   // 放在当前末尾位置，再把数量加 1
    }

    T pop()
    {
        if (size_ == 0) throw std::underflow_error("栈空了");   // 栈空了就报错
        return data_[--size_];   // 先把数量减 1，再返回最上面那个元素
    }

    const T& top() const
    {
        if (size_ == 0) throw std::underflow_error("栈空了");   // 栈空了就报错
        return data_[size_ - 1];   // 只看看栈顶，不拿走
    }

    bool empty() const { return size_ == 0; }              // 栈是不是空的？
    std::size_t size() const { return size_; }             // 现在有几个元素
    static constexpr std::size_t capacity() { return N; }  // 最大能装几个（编译期常量）

private:
    T data_[N]{};            // 存元素的数组，大小就是 N
    std::size_t size_ = 0;   // 当前元素个数，一开始是 0
};

// ---------- 2. 全特化：为某个具体类型单独写一套实现 ----------
template <typename T>
struct TypeInfo {                                 // 默认模板：不知道类型时用的通用版本
    static const char* name() { return "未知类型"; }
    static constexpr bool is_pointer = false;     // 默认认为不是指针
};

template <>
struct TypeInfo<int> {                            // 全特化：T = int
    static const char* name() { return "int"; }
    static constexpr bool is_pointer = false;     // int 不是指针
};

template <>
struct TypeInfo<std::string> {                    // 全特化：T = std::string
    static const char* name() { return "std::string"; }
    static constexpr bool is_pointer = false;     // std::string 不是指针
};

// ---------- 3. 偏特化：只限定「一部分」，比如所有指针类型都走这一套 ----------
template <typename T>
struct TypeInfo<T*> {                             // T* 表示「某种指针」，T 具体是什么都行
    static const char* name() { return "指针"; }
    static constexpr bool is_pointer = true;      // 是，这是指针
};

// ---------- 4. 成员模板：模板类里面的函数自己还能是模板 ----------
template <typename T>
class Wrapper {
public:
    explicit Wrapper(T v) : value_(std::move(v)) {}   // 构造：把值存起来

    // 成员模板：模板类里的函数还能再有自己的模板参数 U（下面只做演示，U 其实没用到）
    template <typename U>
    T convert() const { return static_cast<T>(value_); }   // 把存的值转成 T 类型返回

    const T& get() const { return value_; }   // 取出存的值（引用，不复制）

private:
    T value_;   // 实际存的值
};

int main()
{
    std::cout << "=== 类模板 ===\n";
    StaticStack<int, 4> s;   // 元素是 int、容量是 4 的栈
    std::cout << "容量 = " << decltype(s)::capacity() << "\n";   // decltype(s) 就是 s 的类型
    s.push(1); s.push(2); s.push(3);   // 压入 1、2、3
    std::cout << "栈顶 = " << s.top() << "，大小 = " << s.size() << "\n";
    // 后进先出：最后放进去的 3 先出来，然后是 2
    std::cout << "弹出: " << s.pop() << " " << s.pop() << "\n";

    std::cout << "\n=== 模板默认参数 + 元素类型为 string ===\n";
    StaticStack<std::string> ss;         // 元素是 string 的栈，容量用默认值 16
    ss.push("hello");                    // 压入字符串
    ss.push("template");
    std::cout << "栈顶 = " << ss.top() << "，容量 = " << decltype(ss)::capacity() << "\n";

    std::cout << "\n=== 异常边界 ===\n";
    // 容量只有 1 的栈，硬塞第 2 个元素就会抛异常，被下面的 catch 接住
    try { StaticStack<int, 1> tiny; tiny.push(1); tiny.push(2); }
    catch (const std::exception& e) { std::cout << "  捕获: " << e.what() << "\n"; }

    std::cout << "\n=== 全特化 vs 偏特化 ===\n";
    // 全特化优先于主模板；偏特化匹配「指针」这一类；都不匹配就走主模板
    std::cout << "  TypeInfo<int>::name()          = " << TypeInfo<int>::name() << "\n";
    std::cout << "  TypeInfo<std::string>::name()  = " << TypeInfo<std::string>::name() << "\n";
    std::cout << "  TypeInfo<double>::name()       = " << TypeInfo<double>::name() << "（用主模板）\n";
    std::cout << "  TypeInfo<int*>::name()         = " << TypeInfo<int*>::name() << "（偏特化）\n";
    std::cout << "  is_pointer: int=" << TypeInfo<int>::is_pointer
              << " int*=" << TypeInfo<int*>::is_pointer << "\n";

    std::cout << "\n=== 成员模板 ===\n";
    Wrapper<double> w(3.99);   // 存一个 double
    // 调用成员模板 convert，指定模板参数 U = int（注意：U 没实际用到，返回值仍然是 T=double）
    std::cout << "  存的是 double " << w.get()
              << "，convert<int>() = " << w.convert<int>() << "\n";
    return 0;
}
