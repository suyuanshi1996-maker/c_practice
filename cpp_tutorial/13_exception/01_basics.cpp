// ============================================================
// 01_basics.cpp —— 抛出、捕获、栈展开、标准异常、自定义异常
// ============================================================
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

// 会"喊话"的对象，用来观察栈展开时是否被正确析构
struct Tracker {
    std::string name;
    explicit Tracker(std::string n) : name(std::move(n)) { std::cout << "  + " << name << "\n"; }
    ~Tracker() { std::cout << "  - " << name << "\n"; }
};

// ---------- 1. 自定义异常 ----------
class NetworkError : public std::runtime_error {
public:
    NetworkError(const std::string& msg, int code)
        : std::runtime_error(msg), code_(code) {}
    int code() const { return code_; }
private:
    int code_;
};

// ---------- 2. 可能抛异常的函数 ----------
double divide(double a, double b)
{
    if (b == 0) throw std::invalid_argument("除数不能为 0");
    return a / b;
}

int parse_positive(const std::string& s)
{
    int v = std::stoi(s);                     // 失败会抛 invalid_argument / out_of_range
    if (v <= 0) throw std::domain_error("必须是正数，收到 " + s);
    return v;
}

void connect(const std::string& host)
{
    if (host.empty()) throw NetworkError("主机名为空", 400);
    if (host == "bad") throw NetworkError("连接被拒绝", 503);
    std::cout << "  已连接 " << host << "\n";
}

int main()
{
    // ---------- 3. 基本 try/catch ----------
    std::cout << "=== 基本捕获 ===\n";
    try {
        std::cout << "  10/2 = " << divide(10, 2) << "\n";
        std::cout << "  10/0 = " << divide(10, 0) << "（不会执行到这里）\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "  捕获 invalid_argument: " << e.what() << "\n";
    }

    // ---------- 4. 栈展开：异常穿过函数时局部对象会被析构 ----------
    std::cout << "\n=== 栈展开 ===\n";
    try {
        Tracker t1("外层对象");
        {
            Tracker t2("内层对象");
            throw std::runtime_error("从内层抛出");
        }
    } catch (const std::exception& e) {
        std::cout << "  捕获: " << e.what() << "（注意上面两个对象都正常析构了）\n";
    }

    // ---------- 5. 多个 catch + 顺序（派生在前）----------
    std::cout << "\n=== 多个 catch ===\n";
    std::vector<std::string> inputs{"42", "abc", "999999999999999999999", "0"};
    for (const auto& s : inputs) {
        try {
            std::cout << "  解析 \"" << s << "\" → " << parse_positive(s) << "\n";
        } catch (const std::invalid_argument& e) {
            std::cout << "  解析 \"" << s << "\" 失败（格式错误）: " << e.what() << "\n";
        } catch (const std::out_of_range& e) {
            std::cout << "  解析 \"" << s << "\" 失败（超出范围）: " << e.what() << "\n";
        } catch (const std::domain_error& e) {
            std::cout << "  解析 \"" << s << "\" 失败（业务规则）: " << e.what() << "\n";
        } catch (...) {
            std::cout << "  未知异常\n";
        }
    }

    // ---------- 6. 自定义异常能带额外信息 ----------
    std::cout << "\n=== 自定义异常 ===\n";
    for (const std::string host : {"example.com", "", "bad"}) {
        try {
            connect(host);
        } catch (const NetworkError& e) {
            std::cout << "  网络错误 code=" << e.code() << " msg=" << e.what() << "\n";
        }
    }

    // ---------- 7. 标准库异常都是 std::exception 的派生 ----------
    std::cout << "\n=== 统一按基类捕获 ===\n";
    try {
        std::vector<int> v(3);
        v.at(10) = 1;
    } catch (const std::exception& e) {
        std::cout << "  vector::at 越界: " << e.what() << "\n";
    }

    std::cout << "\n=== 原则 ===\n"
              << "  1) 按 const 引用捕获\n"
              << "  2) 派生类 catch 写在基类前面\n"
              << "  3) 析构函数里绝不抛异常\n"
              << "  4) 不要用异常做正常流程控制（性能差、可读性差）\n";
    return 0;
}