// ============================================================
// 01_syntax.cpp —— 现代 C++ 常用新语法：auto、范围 for、结构化绑定、
//                  constexpr、optional、variant、string_view
// ============================================================
#include <iostream>    // 输入输出，cout 用来往屏幕上打印内容
#include <string>      // std::string：可以随便变长的文字
#include <vector>      // std::vector：能自动变长的数组
#include <map>         // std::map：键和值一一对应的字典
#include <optional>    // std::optional：可能有、也可能没有的值
#include <variant>     // std::variant：同一时间只装一种类型的值
#include <tuple>       // std::tuple：把几个不同类型的数据捆在一起
#include <string_view> // std::string_view：只看文字，不复制一份

// ---------- 1. 结构化绑定 + 返回多值 ----------
struct Result { bool ok; std::string msg; int code; };   // 打包三样结果：成功没、消息、状态码

Result process(int x)
{
    if (x < 0) return {false, "负数非法", 400};   // 输入是负数：返回「失败」结果
    return {true, "成功", 200};                   // 否则返回「成功」结果
}

// ---------- 2. optional：可能「有值」，也可能「没值」 ----------
std::optional<int> find_first_even(const std::vector<int>& v)
{
    for (int x : v) if (x % 2 == 0) return x;   // 找到第一个偶数就直接返回
    return std::nullopt;                        // 一个偶数都没有：明确表示「没找到」
}

// ---------- 3. variant：类型安全的 union，一个变量只装其中一种 ----------
using JsonValue = std::variant<int, double, std::string, bool>;   // 4 选 1 的类型

std::string type_of(const JsonValue& v)
{
    // visit 把 v 里实际装的值取出来交给后面的函数；编译器会检查 4 种类型都覆盖到
    return std::visit([](const auto& x) -> std::string {
        using T = std::decay_t<decltype(x)>;   // 拿到 x 去掉引用等修饰后的真实类型
        if constexpr (std::is_same_v<T, int>)         return "int";
        else if constexpr (std::is_same_v<T, double>) return "double";
        else if constexpr (std::is_same_v<T, std::string>) return "string";
        else                                          return "bool";
    }, v);
}

// ---------- 4. constexpr：编译器在编译时就把结果算好 ----------
constexpr int factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }
constexpr int kFiveFact = factorial(5);          // 编译时就算出 5! = 120

// if constexpr：编译时按类型只留下一个分支，其它分支直接扔掉
template <typename T>
std::string category(T)
{
    if constexpr (std::is_integral_v<T>)        return "整数";   // T 是整数
    else if constexpr (std::is_floating_point_v<T>) return "浮点";   // T 是小数
    else                                        return "其它";   // 其它类型
}

int main()
{
    // ---------- auto 与范围 for ----------
    std::cout << "=== auto + 范围 for ===\n";
    std::vector<std::string> langs{"C++", "Rust", "Go"};   // 一个装满字符串的数组
    // 范围 for：不用下标，把每个元素依次拿出来；const auto& 表示只读引用、不复制
    for (const auto& l : langs) std::cout << "  " << l << "\n";

    // ---------- 结构化绑定 ----------
    std::cout << "\n=== 结构化绑定 ===\n";
    auto [ok, msg, code] = process(-1);   // 把返回的 3 个值一次拆到 3 个变量
    std::cout << "  process(-1) → ok=" << ok << " msg=" << msg << " code=" << code << "\n";

    std::tuple<int, std::string, double> t{1, "元组", 3.14};
    auto [id, name, score] = t;   // 把元组里的 3 个值拆开
    std::cout << "  元组拆开: " << id << " " << name << " " << score << "\n";

    std::map<std::string, int> m{{"a", 1}, {"b", 2}};   // 字典：每个键对应一个值
    for (const auto& [k, v] : m)
        std::cout << "  map 遍历: " << k << "=" << v << "\n";   // 每次直接拆出键和值

    // ---------- optional ----------
    std::cout << "\n=== optional ===\n";
    std::vector<int> nums{1, 3, 4, 7};
    // 有值就用 *r 取出内容；没值走 else
    if (auto r = find_first_even(nums)) std::cout << "  第一个偶数: " << *r << "\n";
    else                                std::cout << "  没有偶数\n";

    std::optional<int> none;   // 默认是空的，也就是「没有值」
    // has_value() 问有没有值；value_or(99) 表示没值就拿 99 顶上
    std::cout << "  空 optional has_value? " << none.has_value()
              << "，value_or(99) = " << none.value_or(99) << "\n";
    // value() 是强行取值：里面是空的就会抛异常，所以用之前要先确认有值
    try { std::cout << none.value() << "\n"; }
    catch (const std::bad_optional_access& e) { std::cout << "  value() 对空 optional 会抛 bad_optional_access\n"; }

    // ---------- variant ----------
    std::cout << "\n=== variant ===\n";
    std::vector<JsonValue> values{42, 3.14, std::string("文本"), true};   // 4 种类型各来一个
    for (const auto& v : values) {
        // index() 告诉你现在装的是第几种类型
        std::cout << "  第 " << v.index() << " 号类型 = " << type_of(v) << "，值 = ";
        std::visit([](const auto& x) { std::cout << x; }, v);   // 把实际的值打印出来
        std::cout << "\n";
    }

    // ---------- constexpr ----------
    std::cout << "\n=== constexpr ===\n";
    static_assert(kFiveFact == 120, "编译期断言：5! 必须是 120");   // 编译时就检查
    std::cout << "  5! = " << kFiveFact << "（编译期算好，运行时零开销）\n";
    std::cout << "  category(42)=" << category(42)
              << " category(1.5)=" << category(1.5)
              << " category(string)=" << category(std::string("x")) << "\n";

    // ---------- string_view ----------
    std::cout << "\n=== string_view ===\n";
    // 数一数文字开头连续有几个字符 c（只借来看，不复制文字）
    auto prefix_len = [](std::string_view sv, char c) {
        std::size_t n = 0;
        while (n < sv.size() && sv[n] == c) ++n;   // 只要还是 c 就继续数
        return n;
    };
    std::cout << "  \"aaabc\" 前导 a 的个数 = " << prefix_len("aaabc", 'a') << "（零拷贝）\n";

    // ---------- auto 的一个注意点 ----------
    std::cout << "\n=== auto 注意 ===\n";
    const int ci = 5;
    auto a1 = ci;        // int：auto 会把 const 丢掉
    const auto a2 = ci;  // const int：显式写 const 才能保留
    std::cout << "  auto 会丢掉顶层 const，需要保留就写 const auto\n";
    (void)a1; (void)a2;   // 告诉编译器「这两个变量我故意不用」，避免警告
    return 0;
}
