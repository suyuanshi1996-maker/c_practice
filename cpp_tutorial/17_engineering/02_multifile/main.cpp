// ============================================================
// main.cpp —— 只负责交互，不关心形状怎么算
// ============================================================
#include "shape.h"

#include <iomanip>
#include <iostream>
#include <vector>

int main()
{
    std::vector<std::unique_ptr<geo::Shape>> shapes;

    try {
        shapes.push_back(geo::make_shape("circle", 2.0));
        shapes.push_back(geo::make_shape("rect", 3.0, 4.0));
        shapes.push_back(geo::make_shape("triangle", 3.0, 4.0, 5.0));
        shapes.push_back(geo::make_shape("circle", 0.5));
    } catch (const std::exception& e) {
        std::cerr << "造形状失败: " << e.what() << "\n";
        return 1;
    }

    // 演示异常：不满足三角形不等式
    try {
        shapes.push_back(geo::make_shape("triangle", 1.0, 1.0, 10.0));
    } catch (const std::exception& e) {
        std::cout << "预期的错误被捕获: " << e.what() << "\n\n";
    }

    std::cout << "=== 多态调用（基类指针 → 派生实现）===\n";
    for (const auto& s : shapes)
        std::cout << "  " << s->describe() << "\n";

    std::cout << "\n=== 汇总 ===\n";
    auto sum = geo::summarize(shapes);
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "  形状个数 = " << sum.count << "\n";
    std::cout << "  总面积   = " << sum.total_area << "\n";
    std::cout << "  总周长   = " << sum.total_perimeter << "\n";
    if (sum.largest) std::cout << "  面积最大 = " << sum.largest->name() << "\n";

    std::cout << "\n=== 这个工程怎么编的 ===\n"
              << "  shape.cpp 和 main.cpp 分别编译成 .o，再链接成 shape_demo\n"
              << "  main.cpp 只 include 了 shape.h（声明），看不到实现细节\n"
              << "  改 shape.cpp 的算法不需要动 main.cpp，这是接口/实现分离的价值\n";
    return 0;
}