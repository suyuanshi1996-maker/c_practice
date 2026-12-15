// ============================================================
// 01_basics.cpp —— 抛异常、接异常、栈展开、标准异常、自定义异常
// ============================================================
#include <iostream>    // 输入输出工具箱
#include <stdexcept>   // 标准异常类型（invalid_argument 等）在这里
#include <string>      // 字符串
#include <vector>      // 动态数组

// 一个会「喊一声」的小对象：创建和销毁时打印名字，用来观察异常发生时有没有被清理
struct Tracker {
    std::string name;
    explicit Tracker(std::string n) : name(std::move(n)) { std::cout << "  + " << name << "\n"; }
    ~Tracker() { std::cout << "  - " << name << "\n"; }   // 对象销毁时自动调用
};

// ---------- 1. 自定义异常：继承 std::runtime_error，顺便多带一个错误码 ----------
class NetworkError : public std::runtime_error {
public:
    NetworkError(const std::string& msg, int code)   // 构造时传入错误信息和错误码
        : std::runtime_error(msg), code_(code) {}
    int code() const { return code_; }   // 把错误码读出来
private:
    int code_;   // 额外保存的错误码
};

// ---------- 2. 可能抛异常的函数 ----------
double divide(double a, double b)
{
    if (b == 0) throw std::invalid_argument("除数不能为 0");   // throw 把异常「扔」出去
    return a / b;
}

int parse_positive(const std::string& s)
{
    // stoi 把字符串转成整数；格式不对抛 invalid_argument，数字太大抛 out_of_range
    int v = std::stoi(s);
    if (v <= 0) throw std::domain_error("必须是正数，收到 " + s);   // 不合要求就报错
    return v;
}

void connect(const std::string& host)
{
    if (host.empty()) throw NetworkError("主机名为空", 400);   // 主机名是空的，抛自定义异常
    if (host == "bad") throw NetworkError("连接被拒绝", 503);   // 模拟连接被拒绝
    std::cout << "  已连接 " << host << "\n";
}

int main()
{
    // ---------- 3. 最基本的 try / catch ----------
    std::cout << "=== 基本捕获 ===\n";
    try {   // try 里面放可能出错的代码
        std::cout << "  10/2 = " << divide(10, 2) << "\n";
        // 这行走到 divide(10, 0) 会直接抛异常，后面的打印不会执行
        std::cout << "  10/0 = " << divide(10, 0) << "（不会执行到这里）\n";
    } catch (const std::invalid_argument& e) {   // 只接 invalid_argument 这种异常
        std::cout << "  捕获 invalid_argument: " << e.what() << "\n";   // e.what() 是错误信息
    }

    // ---------- 4. 栈展开：异常往外飞时，路上的局部对象都会被析构 ----------
    std::cout << "\n=== 栈展开 ===\n";
    try {
        Tracker t1("外层对象");   // 创建两个对象，观察异常发生时它们是否被销毁
        {
            Tracker t2("内层对象");
            throw std::runtime_error("从内层抛出");   // 从内层扔出异常
        }   // t2 本来在这里析构；异常往外飞，会在离开前先清理它
    } catch (const std::exception& e) {
        std::cout << "  捕获: " << e.what() << "（注意上面两个对象都正常析构了）\n";
    }

    // ---------- 5. 多个 catch：从上往下匹配，派生类要写在基类前面 ----------
    std::cout << "\n=== 多个 catch ===\n";
    std::vector<std::string> inputs{"42", "abc", "999999999999999999999", "0"};
    for (const auto& s : inputs) {
        try {
            std::cout << "  解析 \"" << s << "\" → " << parse_positive(s) << "\n";
        } catch (const std::invalid_argument& e) {   // 格式不对（比如 "abc"）
            std::cout << "  解析 \"" << s << "\" 失败（格式错误）: " << e.what() << "\n";
        } catch (const std::out_of_range& e) {   // 数字太大，超出 int 能存的范围
            std::cout << "  解析 \"" << s << "\" 失败（超出范围）: " << e.what() << "\n";
        } catch (const std::domain_error& e) {   // 数值合法但不符合要求（比如 0）
            std::cout << "  解析 \"" << s << "\" 失败（业务规则）: " << e.what() << "\n";
        } catch (...) {   // 省略号表示「剩下任何异常都接住」
            std::cout << "  未知异常\n";
        }
    }

    // ---------- 6. 自定义异常能带上额外的信息 ----------
    std::cout << "\n=== 自定义异常 ===\n";
    for (const std::string host : {"example.com", "", "bad"}) {   // 后两种会出错
        try {
            connect(host);
        } catch (const NetworkError& e) {   // 专门接自定义的 NetworkError
            std::cout << "  网络错误 code=" << e.code() << " msg=" << e.what() << "\n";
        }
    }

    // ---------- 7. 标准库的异常都继承自 std::exception，可以一把接住 ----------
    std::cout << "\n=== 统一按基类捕获 ===\n";
    try {
        std::vector<int> v(3);   // 有 3 个元素，下标是 0、1、2
        v.at(10) = 1;   // 下标 10 越界，at() 会抛异常
    } catch (const std::exception& e) {   // 所有标准异常的老祖宗，能接住各种标准异常
        std::cout << "  vector::at 越界: " << e.what() << "\n";
    }

    std::cout << "\n=== 原则 ===\n"
              << "  1) 按 const 引用捕获\n"
              << "  2) 派生类 catch 写在基类前面\n"
              << "  3) 析构函数里绝不抛异常\n"
              << "  4) 不要用异常做正常流程控制（性能差、可读性差）\n";
    return 0;
}
