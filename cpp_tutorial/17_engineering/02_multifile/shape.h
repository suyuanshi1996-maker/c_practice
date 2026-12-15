// ============================================================
// shape.h —— 形状库的公开接口（只放声明，告诉别人有哪些东西能用）
// 编译方式：这个目录用 CMake 构建，见 CMakeLists.txt
//   cmake -S . -B build && cmake --build build -j && ./build/shape_demo
// ============================================================
#pragma once                       // 让同一个 .cpp 多次包含它时只生效一次，防止重复定义

#include <memory>                  // std::unique_ptr（独占所有权的智能指针）
#include <string>                  // std::string
#include <vector>                  // std::vector（长度可变的数组）

namespace geo {   // 所有形状相关的东西都放在 geo 这个命名空间里

// ---------- 抽象基类 Shape：只规定「有哪些功能」，不写具体算法 ----------
class Shape {
public:
    virtual ~Shape() = default;   // 有虚函数的类必须有虚析构，删除子类时才能正确清理

    virtual double area() const = 0;            // 纯虚函数：子类必须自己实现「算面积」
    virtual double perimeter() const = 0;       // 纯虚函数：子类必须自己实现「算周长」
    virtual std::string name() const = 0;       // 纯虚函数：子类必须自己实现「返回名字」

    // 通用功能：所有形状都能用，不用每个子类重复写
    virtual std::string describe() const;       // 具体实现在 shape.cpp
};

// ---------- 三个具体形状：各自实现 Shape 要求的函数 ----------
class Circle : public Shape {   // 圆，继承自 Shape
public:
    explicit Circle(double r);   // 构造函数：传半径 r（explicit 防止意外的隐式转换）
    double area() const override;   // override：明确表示「重写基类的虚函数」
    double perimeter() const override;
    std::string name() const override;
private:
    double r_;   // 圆的半径
};

class Rect : public Shape {   // 矩形
public:
    Rect(double w, double h);   // 构造函数：传宽和高
    double area() const override;
    double perimeter() const override;
    std::string name() const override;
private:
    double w_, h_;   // 宽和高
};

class Triangle : public Shape {   // 三角形
public:
    Triangle(double a, double b, double c);     // 构造函数：传三条边
    double area() const override;               // 用海伦公式算面积
    double perimeter() const override;
    std::string name() const override;
private:
    double a_, b_, c_;   // 三条边
};

// ---------- 工厂函数：按类型名造出对应形状，返回基类的智能指针 ----------
std::unique_ptr<Shape> make_shape(const std::string& type, double p1, double p2 = 0, double p3 = 0);
// 上面这行：type 是形状名，p1/p2/p3 是尺寸参数（后两个有默认值 0，可以省略不传）

// ---------- 汇总信息：把一组形状的统计结果装在一起 ----------
struct Summary {
    double total_area;   // 所有形状的面积之和
    double total_perimeter;   // 所有形状的周长之和
    std::size_t count;   // 形状的个数（size_t 常用来表示数量或下标）
    const Shape* largest;                       // 只借用面积最大者的地址，不负责释放
};

// 统计一组形状：返回它们的汇总信息
Summary summarize(const std::vector<std::unique_ptr<Shape>>& shapes);

}  // namespace geo
