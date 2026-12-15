// ============================================================
// 01_struct.cpp —— 结构体：打包数据、初始化、内存对齐、嵌套、传参
// ============================================================
#include <iostream>
#include <string>
#include <cstddef>   // offsetof：查成员在结构体里的字节位置

// ---- 1. 最简单的结构体：把几个数据打包到一起 ----
struct Point {
    int x;
    int y;
};

// ---- 2. 带默认值和成员函数的 struct（C++11 起支持）----
struct Rectangle {
    int w = 0;   // 不写初始值时默认是 0
    int h = 0;

    int area() const { return w * h; }        // const：这个函数不修改对象内容，只算面积
    bool is_square() const { return w == h; }   // 宽等于高就是正方形
};

// ---- 3. 嵌套结构体：用来表达「有层次的数据」 ----
struct Student {
    std::string name;
    int age = 0;
    struct Score {   // 学生里面还包着一张成绩单
        int math = 0;
        int english = 0;
    } score;         // 直接内嵌一个 Score 类型的成员
};

// ---- 4. 内存对齐：同样的数据，成员换个顺序占的空间就不一样 ----
struct BadOrder  { char c; int i; char d; double x; };   // 大小穿插着放，会浪费空间
struct GoodOrder { double x; int i; char c; char d; };   // 大的放前面，小的挤后面

// offsetof 能查到某个成员在结构体里的字节偏移（从结构体开头数第几个字节）
int main()
{
    // ---------- 聚合初始化：按成员顺序挨个填值 ----------
    Point p1{3, 4};                 // x=3, y=4
    Point p2{.x = 5, .y = 6};       // C++20 指定名字初始化，写清楚名字可读性最好
    std::cout << "p1 = (" << p1.x << "," << p1.y << ")\n";
    std::cout << "p2 = (" << p2.x << "," << p2.y << ")\n";

    std::cout << "\n=== 成员函数 ===\n";
    Rectangle r{4, 6};
    std::cout << "4x6 面积 = " << r.area() << "，是正方形? " << r.is_square() << "\n";
    Rectangle sq{5, 5};
    std::cout << "5x5 面积 = " << sq.area() << "，是正方形? " << sq.is_square() << "\n";

    std::cout << "\n=== 嵌套 ===\n";
    Student s{"张三", 20, {95, 88}};   // 外层的名字、年龄，里面再套一层成绩
    std::cout << s.name << " 数学 " << s.score.math << " 英语 " << s.score.english << "\n";

    std::cout << "\n=== 内存对齐（同一个数据，两种顺序）===\n";
    std::cout << "BadOrder  sizeof = " << sizeof(BadOrder)  << "\n";
    std::cout << "GoodOrder sizeof = " << sizeof(GoodOrder) << "\n";
    std::cout << "成员偏移: c=" << offsetof(BadOrder, c)
              << " i=" << offsetof(BadOrder, i)
              << " d=" << offsetof(BadOrder, d)
              << " x=" << offsetof(BadOrder, x) << "\n";
    std::cout << "→ 把大的成员放前面，能少占内存（大对象/数组里差别可观）\n";

    // ---------- 传参：结构体通常传 const 引用，避免整个拷贝 ----------
    // 用 lambda（就地定义的小函数）演示：参数用 const 引用，不拷贝整个结构体
    auto print = [](const Point& pt) { std::cout << "(" << pt.x << "," << pt.y << ")"; };
    std::cout << "\n传 const 引用打印: ";
    print(p1);
    std::cout << "\n";

    // ---------- 结构体可以整体赋值、比较（C++20 加 operator== = default 能自动生成）----------
    Point a{1, 2}, b{1, 2};
    std::cout << "a == b ? " << (a.x == b.x && a.y == b.y) << "（逐字段比较；C++20 加 operator== = default 可自动生成）\n";
    return 0;
}
