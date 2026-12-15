// ============================================================
// main.cpp —— 只负责使用形状和展示结果，不关心每个形状具体怎么算
// ============================================================
#include "shape.h"

#include <iomanip>
#include <iostream>
#include <vector>

int main()
{
    // 用基类指针的智能指针装各种形状，统一管理
    std::vector<std::unique_ptr<geo::Shape>> shapes;

    // 创建形状放在 try 里：如果参数不合法会抛异常，在这里提前接住
    try {
        shapes.push_back(geo::make_shape("circle", 2.0));   // 半径 2 的圆
        shapes.push_back(geo::make_shape("rect", 3.0, 4.0));   // 3×4 的矩形
        shapes.push_back(geo::make_shape("triangle", 3.0, 4.0, 5.0));   // 三边 3、4、5
        shapes.push_back(geo::make_shape("circle", 0.5));   // 半径 0.5 的圆
    } catch (const std::exception& e) {   // 捕获异常，并拿到错误说明
        std::cerr << "造形状失败: " << e.what() << "\n";   // 错误信息打印到标准错误
        return 1;   // 返回非 0 表示程序出错退出
    }

    // 演示异常：三边 1、1、10 拼不成三角形（两边之和必须大于第三边）
    try {
        shapes.push_back(geo::make_shape("triangle", 1.0, 1.0, 10.0));
    } catch (const std::exception& e) {   // 果然抛异常了，在这里接住并打印
        std::cout << "预期的错误被捕获: " << e.what() << "\n\n";
    }

    std::cout << "=== 多态调用（基类指针 → 派生实现）===\n";
    for (const auto& s : shapes)   // 挨个取出形状
        std::cout << "  " << s->describe() << "\n";   // 自动调用该形状自己的算法

    std::cout << "\n=== 汇总 ===\n";
    auto sum = geo::summarize(shapes);   // 一次性算出个数、总面积、总周长和最大者
    std::cout << std::fixed << std::setprecision(3);   // 之后的小数都固定显示 3 位
    std::cout << "  形状个数 = " << sum.count << "\n";
    std::cout << "  总面积   = " << sum.total_area << "\n";
    std::cout << "  总周长   = " << sum.total_perimeter << "\n";
    if (sum.largest) std::cout << "  面积最大 = " << sum.largest->name() << "\n";   // 有形状才打印

    std::cout << "\n=== 这个工程怎么编的 ===\n"
              << "  shape.cpp 和 main.cpp 分别编译成 .o，再链接成 shape_demo\n"
              << "  main.cpp 只 include 了 shape.h（声明），看不到实现细节\n"
              << "  改 shape.cpp 的算法不需要动 main.cpp，这是接口/实现分离的价值\n";
    return 0;
}
