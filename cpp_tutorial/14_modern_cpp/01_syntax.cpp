// ============================================================
// 01_syntax.cpp —— auto、范围 for、结构化绑定、constexpr、optional、variant
// ============================================================
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <optional>
#include <variant>
#include <tuple>
#include <string_view>

// ---------- 1. 结构化绑定 + 返回多值 ----------
struct Result { bool ok; std::string msg; int code; };

Result process(int x)
{
    if (x < 0) return {false, "负数非法", 400};
    return {true, "成功", 200};
}

// ---------- 2. optional：可能没有返回值 ----------
std::optional<int> find_first_even(const std::vector<int>& v)
{
    for (int x : v) if (x % 2 == 0) return x;
    return std::nullopt;                 // 明确表达"没找到"
}

// ---------- 3. variant：类型安全的 union ----------
using JsonValue = std::variant<int, double, std::string, bool>;

std::string type_of(const JsonValue& v)
{
    // std::visit + if constexpr 或重载，编译器保证覆盖所有类型
    return std::visit([](const auto& x) -> std::string {
        using T = std::decay_t<decltype(x)>;
        if constexpr (std::is_same_v<T, int>)         return "int";
        else if constexpr (std::is_same_v<T, double>) return "double";
        else if constexpr (std::is_same_v<T, std::string>) return "string";
        else                                          return "bool";
    }, v);
}

// ---------- 4. constexpr：编译期就能算完 ----------
constexpr int factorial(int n) { return n <= 1 ? 1 : n * factorial(n - 1); }
constexpr int kFiveFact = factorial(5);          // 编译期常量

// if constexpr 在编译期裁掉分支
template <typename T>
std::string category(T)
{
    if constexpr (std::is_integral_v<T>)        return "整数";
    else if constexpr (std::is_floating_point_v<T>) return "浮点";
    else                                        return "其它";
}

int main()
{
    // ---------- auto 与范围 for ----------
    std::cout << "=== auto + 范围 for ===\n";
    std::vector<std::string> langs{"C++", "Rust", "Go"};
    for (const auto& l : langs) std::cout << "  " << l << "\n";

    // ---------- 结构化绑定 ----------
    std::cout << "\n=== 结构化绑定 ===\n";
    auto [ok, msg, code] = process(-1);
    std::cout << "  process(-1) → ok=" << ok << " msg=" << msg << " code=" << code << "\n";

    std::tuple<int, std::string, double> t{1, "元组", 3.14};
    auto [id, name, score] = t;
    std::cout << "  元组拆开: " << id << " " << name << " " << score << "\n";

    std::map<std::string, int> m{{"a", 1}, {"b", 2}};
    for (const auto& [k, v] : m)
        std::cout << "  map 遍历: " << k << "=" << v << "\n";

    // ---------- optional ----------
    std::cout << "\n=== optional ===\n";
    std::vector<int> nums{1, 3, 4, 7};
    if (auto r = find_first_even(nums)) std::cout << "  第一个偶数: " << *r << "\n";
    else                                std::cout << "  没有偶数\n";

    std::optional<int> none;
    std::cout << "  空 optional has_value? " << none.has_value()
              << "，value_or(99) = " << none.value_or(99) << "\n";
    try { std::cout << none.value() << "\n"; }
    catch (const std::bad_optional_access& e) { std::cout << "  value() 对空 optional 会抛 bad_optional_access\n"; }

    // ---------- variant ----------
    std::cout << "\n=== variant ===\n";
    std::vector<JsonValue> values{42, 3.14, std::string("文本"), true};
    for (const auto& v : values) {
        std::cout << "  第 " << v.index() << " 号类型 = " << type_of(v) << "，值 = ";
        std::visit([](const auto& x) { std::cout << x; }, v);
        std::cout << "\n";
    }

    // ---------- constexpr ----------
    std::cout << "\n=== constexpr ===\n";
    static_assert(kFiveFact == 120, "编译期断言：5! 必须是 120");
    std::cout << "  5! = " << kFiveFact << "（编译期算好，运行时零开销）\n";
    std::cout << "  category(42)=" << category(42)
              << " category(1.5)=" << category(1.5)
              << " category(string)=" << category(std::string("x")) << "\n";

    // ---------- string_view ----------
    std::cout << "\n=== string_view ===\n";
    auto prefix_len = [](std::string_view sv, char c) {
        std::size_t n = 0;
        while (n < sv.size() && sv[n] == c) ++n;
        return n;
    };
    std::cout << "  \"aaabc\" 前导 a 的个数 = " << prefix_len("aaabc", 'a') << "（零拷贝）\n";

    // ---------- auto 的一个注意点 ----------
    std::cout << "\n=== auto 注意 ===\n";
    const int ci = 5;
    auto a1 = ci;        // int，const 丢了
    const auto a2 = ci;  // const int，保留
    std::cout << "  auto 会丢掉顶层 const，需要保留就写 const auto\n";
    (void)a1; (void)a2;
    return 0;
}