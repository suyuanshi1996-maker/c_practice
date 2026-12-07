// ============================================================
// 01_namespace.cpp —— 命名空间、inline 变量、匿名命名空间、ADL
// ============================================================
#include <iostream>
#include <string>
#include <vector>

// ---------- 1. 命名空间隔离同名符号 ----------
namespace math {
    constexpr double pi = 3.14159265358979;
    double circle_area(double r) { return pi * r * r; }
}

namespace physics {
    constexpr double pi = 3.14;                 // 同名不同值，各用各的
    double circle_area(double r) { return pi * r * r; }
}

// ---------- 2. 嵌套命名空间（C++17 可简写）----------
namespace app::net::http {
    struct Request { std::string path; };
    inline constexpr const char* kVersion = "1.1";   // C++17 inline 变量，头文件里安全
}

// ---------- 3. 匿名命名空间 = 本翻译单元私有（替代 static）----------
namespace {
    int internal_counter = 0;                   // 别的 .cpp 看不到
    void bump() { ++internal_counter; }
}

// ---------- 4. 别名 ----------
namespace fs = app::net::http;

// ---------- 5. ADL：参数类型所在的命名空间会被自动搜索 ----------
namespace geo {
    struct Point { double x, y; };
    double norm(const Point& p) { return p.x * p.x + p.y * p.y; }   // 不需要写 geo::
}

int main()
{
    std::cout << "=== 命名空间隔离 ===\n";
    std::cout << "  math::circle_area(1)    = " << math::circle_area(1) << "\n";
    std::cout << "  physics::circle_area(1) = " << physics::circle_area(1) << "\n";

    // 只引入需要的符号，不要 using namespace std 在头文件里
    {
        using math::pi;
        std::cout << "  using math::pi 后 pi = " << pi << "\n";
    }

    std::cout << "\n=== 嵌套命名空间 ===\n";
    fs::Request req{"/index.html"};
    std::cout << "  path = " << req.path << "，HTTP 版本 = " << fs::kVersion << "\n";

    std::cout << "\n=== 匿名命名空间（内部链接）===\n";
    bump(); bump();
    std::cout << "  internal_counter = " << internal_counter
              << "（只能本文件访问）\n";

    std::cout << "\n=== ADL（实参依赖查找）===\n";
    geo::Point p{3, 4};
    std::cout << "  norm(p) 不写 geo:: 也能找到 = " << norm(p) << "\n";

    std::cout << "\n=== 工程规范 ===\n"
              << "  ✅ 库代码放在自己的命名空间里\n"
              << "  ✅ 头文件里绝不写 using namespace\n"
              << "  ✅ 实现文件里可以用 using 缩短书写\n"
              << "  ❌ 全局 using namespace std;  —— 会在大型项目里引发无数歧义\n";
    return 0;
}