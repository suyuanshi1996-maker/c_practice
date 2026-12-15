// ============================================================
// 02_move_forward.cpp —— 移动语义、完美转发、引用折叠
// ============================================================
#include <iostream>     // 输入输出
#include <string>
#include <vector>
#include <utility>      // std::move / std::forward 在这里
#include <type_traits>  // 类型判断小工具（is_lvalue_reference_v 等）

// ---------- 1. 一个能观察「拷贝 vs 移动」的类 ----------
// 每次被拷贝或移动，它都会打印一行字，方便看清到底调用了哪个
class Tracked {
public:
    std::string data;   // 真正存的数据
    explicit Tracked(std::string d) : data(std::move(d)) {}   // 构造时直接把 d 搬进来

    // 拷贝构造：复制一份别人的数据
    Tracked(const Tracked& o) : data(o.data) { std::cout << "    [拷贝构造]\n"; }
    // 移动构造：把别人的数据「搬」过来
    Tracked(Tracked&& o) noexcept : data(std::move(o.data)) { std::cout << "    [移动构造]\n"; }

    // 拷贝赋值：a = b，把 b 复制一份给 a
    Tracked& operator=(const Tracked& o) { data = o.data; std::cout << "    [拷贝赋值]\n"; return *this; }
    // 移动赋值：a = std::move(b)，把 b 的数据搬给 a
    Tracked& operator=(Tracked&& o) noexcept { data = std::move(o.data); std::cout << "    [移动赋值]\n"; return *this; }
};

// ---------- 2. 转发引用（universal reference）与引用折叠 ----------
// 模板里的 T&& 像照妖镜：
//   传左值（有名字的变量） → T 推导成 X&，结果还是 X&
//   传右值（临时的值）     → T 推导成 X，结果是 X&&
template <typename T>
void what_is_it(T&& v)
{
    if constexpr (std::is_lvalue_reference_v<T>) std::cout << "    收到左值引用\n";
    else                                        std::cout << "    收到右值引用\n";
}

// ---------- 3. 完美转发：把参数「原封不动」传给下一层 ----------
void sink(const std::string& s) { std::cout << "    sink 收到左值: " << s << "\n"; }
void sink(std::string&& s)      { std::cout << "    sink 收到右值: " << s << "\n"; }

template <typename T>
void relay_bad(T v)  { sink(v); }                     // ❌ 参数有了名字就变成左值

template <typename T>
void relay_good(T&& v) { sink(std::forward<T>(v)); }   // ✅ forward 保留原本的左/右值身份

// ---------- 4. 可变参数完美转发：参数个数不限，全原样转发 ----------
template <typename... Args>
auto make_vector(Args&&... args)
{
    std::vector<std::string> v;
    v.reserve(sizeof...(args));   // 提前留好空间：参数有几个就留几个
    (v.emplace_back(std::forward<Args>(args)), ...);   // 折叠表达式：每个参数挨个塞进去
    return v;
}

int main()
{
    std::cout << "=== std::move 只是类型转换 ===\n";
    Tracked a("原始数据");
    std::cout << "  Tracked b = a;\n";
    Tracked b = a;                          // 拷贝构造：复制一份，a 不变
    std::cout << "  Tracked c = std::move(a);\n";
    Tracked c = std::move(a);               // 移动构造：把 a 的数据搬走，a.data 变空
    std::cout << "  移动后 a.data = [" << a.data << "]，c.data = " << c.data << "\n";

    std::cout << "\n=== 赋值也要区分 ===\n";
    b = c;                                  // 拷贝赋值
    b = std::move(c);                       // 移动赋值

    std::cout << "\n=== 引用折叠（转发引用）===\n";
    int x = 1;
    std::cout << "  传左值 x：";   // 有名字的变量 → 左值
    what_is_it(x);
    std::cout << "  传右值 1：";   // 临时数字 1 → 右值
    what_is_it(1);
    std::cout << "  传 std::move(x)：";   // move 把左值强行变成右值
    what_is_it(std::move(x));

    std::cout << "\n=== 为什么要 std::forward ===\n";
    std::string s = "可左可右";
    std::cout << "  relay_bad(s)：";
    relay_bad(s);
    // relay_bad 接收后 v 有了名字，永远当左值传下去，所以下面也打印左值
    std::cout << "  relay_bad(std::move(s))（还是被当成左值）：";
    relay_bad(std::move(s));
    // relay_good 用 forward 把原本身份带下去：左值还是左值，右值还是右值
    std::cout << "  relay_good(s)：";
    relay_good(s);
    std::cout << "  relay_good(std::string(\"临时\"))：";
    relay_good(std::string("临时"));

    std::cout << "\n=== 可变参数完美转发 ===\n";
    auto vec = make_vector(std::string("A"), "B", std::string("C"));   // 一次传 3 个参数
    std::cout << "  构造出 " << vec.size() << " 个元素: ";
    for (const auto& e : vec) std::cout << e << " ";
    std::cout << "\n";

    std::cout << "\n=== 三条结论 ===\n"
              << "  1) std::move 不搬任何东西，只是把左值转成右值引用\n"
              << "  2) 移动后的对象仍然合法（可析构可赋值），但值是「未指定」的\n"
              << "  3) 模板里 T&& 是转发引用，要用 std::forward<T> 原样转发\n";
    return 0;
}
