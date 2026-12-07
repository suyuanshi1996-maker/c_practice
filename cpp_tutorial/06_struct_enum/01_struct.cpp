// ============================================================
// 01_struct.cpp —— 结构体：聚合初始化、对齐、嵌套、传参
// ============================================================
#include <iostream>
#include <string>
#include <cstddef>

// ---- 1. 最朴素的聚合体 ----
struct Point {
    int x;
    int y;
};

// ---- 2. 带默认值和成员函数的 struct（C++11 起可以）----
struct Rectangle {
    int w = 0;
    int h = 0;

    int area() const { return w * h; }        // const 成员函数：不修改对象
    bool is_square() const { return w == h; }
};

// ---- 3. 嵌套结构体：表达"有层次的数据" ----
struct Student {
    std::string name;
    int age = 0;
    struct Score {
        int math = 0;
        int english = 0;
    } score;                                   // 直接内嵌一个 Score
};

// ---- 4. 内存对齐：同一个数据，换个顺序大小就不同 ----
struct BadOrder  { char c; int i; char d; double x; };
struct GoodOrder { double x; int i; char c; char d; };

// offsetof 能查到每个成员在结构体里的字节偏移
int main()
{
    // ---------- 聚合初始化 ----------
    Point p1{3, 4};                 // 按顺序
    Point p2{.x = 5, .y = 6};       // C++20 指定初始化器，可读性最好
    std::cout << "p1 = (" << p1.x << "," << p1.y << ")\n";
    std::cout << "p2 = (" << p2.x << "," << p2.y << ")\n";

    std::cout << "\n=== 成员函数 ===\n";
    Rectangle r{4, 6};
    std::cout << "4x6 面积 = " << r.area() << "，是正方形? " << r.is_square() << "\n";
    Rectangle sq{5, 5};
    std::cout << "5x5 面积 = " << sq.area() << "，是正方形? " << sq.is_square() << "\n";

    std::cout << "\n=== 嵌套 ===\n";
    Student s{"张三", 20, {95, 88}};
    std::cout << s.name << " 数学 " << s.score.math << " 英语 " << s.score.english << "\n";

    std::cout << "\n=== 内存对齐（同一个数据，两种顺序）===\n";
    std::cout << "BadOrder  sizeof = " << sizeof(BadOrder)  << "\n";
    std::cout << "GoodOrder sizeof = " << sizeof(GoodOrder) << "\n";
    std::cout << "成员偏移: c=" << offsetof(BadOrder, c)
              << " i=" << offsetof(BadOrder, i)
              << " d=" << offsetof(BadOrder, d)
              << " x=" << offsetof(BadOrder, x) << "\n";
    std::cout << "→ 把大的成员放前面，能少占内存（大对象/数组里差别可观）\n";

    // ---------- 传参：结构体建议传 const 引用 ----------
    auto print = [](const Point& pt) { std::cout << "(" << pt.x << "," << pt.y << ")"; };
    std::cout << "\n传 const 引用打印: ";
    print(p1);
    std::cout << "\n";

    // ---------- 结构体可以整体赋值、比较（C++20 自动生成 ==）----------
    Point a{1, 2}, b{1, 2};
    std::cout << "a == b ? " << (a.x == b.x && a.y == b.y) << "（逐字段比较；C++20 加 operator== = default 可自动生成）\n";
    return 0;
}