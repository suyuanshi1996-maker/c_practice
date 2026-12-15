// ============================================================
// 01_namespace.cpp —— 命名空间、inline 变量、匿名命名空间、ADL
// ============================================================
#include <iostream>
#include <string>
#include <vector>

// ---------- 1. 命名空间：把同名的东西隔开，避免打架 ----------
namespace math {   // 建一个叫 math 的「小房间」，里面的名字只属于它
    constexpr double pi = 3.14159265358979;   // 这就是 math 房间里的 pi
    double circle_area(double r) { return pi * r * r; }   // 圆面积 = π × r × r
}

namespace physics {   // 再建一个 physics 房间，和 math 互不干扰
    constexpr double pi = 3.14;                 // 同名但值不同，各用各的
    double circle_area(double r) { return pi * r * r; }
}

// ---------- 2. 嵌套命名空间：房间套房间（C++17 可以连着写）----------
namespace app::net::http {   // 相当于 app 里套 net，net 里再套 http
    struct Request { std::string path; };   // 表示一次网络请求，里面只存了路径
    inline constexpr const char* kVersion = "1.1";   // C++17 新特性，多个文件包含也不会重定义
}

// ---------- 3. 匿名命名空间：只给当前这个 .cpp 文件自己用 ----------
namespace {   // 没起名字的命名空间，相当于给本文件开个「私人抽屉」
    int internal_counter = 0;                   // 别的 .cpp 文件看不到，也改不了
    void bump() { ++internal_counter; }   // 把计数器加 1
}

// ---------- 4. 别名：给很长的命名空间起个短名字 ----------
namespace fs = app::net::http;   // 以后写 fs 就等于写 app::net::http

// ---------- 5. ADL：调用函数时，会自动去参数类型所在的命名空间里找 ----------
namespace geo {
    struct Point { double x, y; };   // 平面上的一个点
    double norm(const Point& p) { return p.x * p.x + p.y * p.y; }   // 到原点距离的平方
}

int main()
{
    std::cout << "=== 命名空间隔离 ===\n";
    // 同名函数放在不同房间里，各算各的：math 用精确 pi，physics 用 3.14
    std::cout << "  math::circle_area(1)    = " << math::circle_area(1) << "\n";
    std::cout << "  physics::circle_area(1) = " << physics::circle_area(1) << "\n";

    // 只把需要的名字拿进来用，不要在头文件里写 using namespace std
    {
        using math::pi;   // 只引入 math 里的 pi，只在这个花括号范围内有效
        std::cout << "  using math::pi 后 pi = " << pi << "\n";
    }

    std::cout << "\n=== 嵌套命名空间 ===\n";
    fs::Request req{"/index.html"};   // 用别名 fs 创建一个请求对象
    std::cout << "  path = " << req.path << "，HTTP 版本 = " << fs::kVersion << "\n";

    std::cout << "\n=== 匿名命名空间（内部链接）===\n";
    bump(); bump();   // 调用本文件私有的函数两次，计数器变成 2
    std::cout << "  internal_counter = " << internal_counter
              << "（只能本文件访问）\n";

    std::cout << "\n=== ADL（实参依赖查找）===\n";
    geo::Point p{3, 4};   // 创建 geo 命名空间里的点
    // ADL 的效果：调用 norm(p) 时虽然没写 geo::，但编译器看到参数是 geo::Point，
    // 会自动去 geo 房间找 norm，所以能找到
    std::cout << "  norm(p) 不写 geo:: 也能找到 = " << norm(p) << "\n";

    std::cout << "\n=== 工程规范 ===\n"
              << "  ✅ 库代码放在自己的命名空间里\n"
              << "  ✅ 头文件里绝不写 using namespace\n"
              << "  ✅ 实现文件里可以用 using 缩短书写\n"
              << "  ❌ 全局 using namespace std;  —— 会在大型项目里引发无数歧义\n";
    return 0;
}
