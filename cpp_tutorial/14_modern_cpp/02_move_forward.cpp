// ============================================================
// 02_move_forward.cpp —— 移动语义、完美转发、引用折叠
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <type_traits>

// ---------- 1. 一个能观察"拷贝 vs 移动"的类 ----------
class Tracked {
public:
    std::string data;
    explicit Tracked(std::string d) : data(std::move(d)) {}

    Tracked(const Tracked& o) : data(o.data) { std::cout << "    [拷贝构造]\n"; }
    Tracked(Tracked&& o) noexcept : data(std::move(o.data)) { std::cout << "    [移动构造]\n"; }

    Tracked& operator=(const Tracked& o) { data = o.data; std::cout << "    [拷贝赋值]\n"; return *this; }
    Tracked& operator=(Tracked&& o) noexcept { data = std::move(o.data); std::cout << "    [移动赋值]\n"; return *this; }
};

// ---------- 2. 转发引用（universal reference）与引用折叠 ----------
// T&& 在模板里：传左值 → T 推导为 X&，折叠成 X&；传右值 → T 推导为 X，得到 X&&
template <typename T>
void what_is_it(T&& v)
{
    if constexpr (std::is_lvalue_reference_v<T>) std::cout << "    收到左值引用\n";
    else                                        std::cout << "    收到右值引用\n";
}

// ---------- 3. 完美转发：原样把参数传给下层 ----------
void sink(const std::string& s) { std::cout << "    sink 收到左值: " << s << "\n"; }
void sink(std::string&& s)      { std::cout << "    sink 收到右值: " << s << "\n"; }

template <typename T>
void relay_bad(T v)  { sink(v); }                     // ❌ 永远传左值给 sink（丢失右值性）

template <typename T>
void relay_good(T&& v) { sink(std::forward<T>(v)); }   // ✅ 保持原始值类别

// ---------- 4. 可变参数完美转发 ----------
template <typename... Args>
auto make_vector(Args&&... args)
{
    std::vector<std::string> v;
    v.reserve(sizeof...(args));
    (v.emplace_back(std::forward<Args>(args)), ...);   // 折叠表达式逐个转发
    return v;
}

int main()
{
    std::cout << "=== std::move 只是类型转换 ===\n";
    Tracked a("原始数据");
    std::cout << "  Tracked b = a;\n";
    Tracked b = a;                          // 拷贝
    std::cout << "  Tracked c = std::move(a);\n";
    Tracked c = std::move(a);               // 移动：a.data 被搬空
    std::cout << "  移动后 a.data = [" << a.data << "]，c.data = " << c.data << "\n";

    std::cout << "\n=== 赋值也要区分 ===\n";
    b = c;                                  // 拷贝赋值
    b = std::move(c);                       // 移动赋值

    std::cout << "\n=== 引用折叠（转发引用）===\n";
    int x = 1;
    std::cout << "  传左值 x：";
    what_is_it(x);
    std::cout << "  传右值 1：";
    what_is_it(1);
    std::cout << "  传 std::move(x)：";
    what_is_it(std::move(x));

    std::cout << "\n=== 为什么要 std::forward ===\n";
    std::string s = "可左可右";
    std::cout << "  relay_bad(s)：";
    relay_bad(s);
    std::cout << "  relay_bad(std::move(s))（还是被当成左值）：";
    relay_bad(std::move(s));
    std::cout << "  relay_good(s)：";
    relay_good(s);
    std::cout << "  relay_good(std::string(\"临时\"))：";
    relay_good(std::string("临时"));

    std::cout << "\n=== 可变参数完美转发 ===\n";
    auto vec = make_vector(std::string("A"), "B", std::string("C"));
    std::cout << "  构造出 " << vec.size() << " 个元素: ";
    for (const auto& e : vec) std::cout << e << " ";
    std::cout << "\n";

    std::cout << "\n=== 三条结论 ===\n"
              << "  1) std::move 不搬任何东西，只是把左值转成右值引用\n"
              << "  2) 移动后的对象仍然合法（可析构可赋值），但值是「未指定」的\n"
              << "  3) 模板里 T&& 是转发引用，要用 std::forward<T> 原样转发\n";
    return 0;
}