// ============================================================
// shape.h —— 形状库的公开接口（只放声明）
// 编译方式：这个目录用 CMake 构建，见 CMakeLists.txt
//   cmake -S . -B build && cmake --build build -j && ./build/shape_demo
// ============================================================
#pragma once                       // 防止同一个 .cpp 里重复包含本头文件

#include <memory>                  // std::unique_ptr
#include <string>                  // std::string
#include <vector>

namespace geo {

// ---------- 抽象基类：只规定接口 ----------
class Shape {
public:
    virtual ~Shape() = default;                 // 有虚函数就必须有虚析构

    virtual double area() const = 0;            // 纯虚：子类必须实现
    virtual double perimeter() const = 0;
    virtual std::string name() const = 0;

    // 非纯虚的通用功能：所有形状都能用
    virtual std::string describe() const;       // 定义在 shape.cpp
};

// ---------- 三个具体形状 ----------
class Circle : public Shape {
public:
    explicit Circle(double r);
    double area() const override;
    double perimeter() const override;
    std::string name() const override;
private:
    double r_;
};

class Rect : public Shape {
public:
    Rect(double w, double h);
    double area() const override;
    double perimeter() const override;
    std::string name() const override;
private:
    double w_, h_;
};

class Triangle : public Shape {
public:
    Triangle(double a, double b, double c);     // 三边
    double area() const override;               // 海伦公式
    double perimeter() const override;
    std::string name() const override;
private:
    double a_, b_, c_;
};

// ---------- 工厂：根据类型名造对象，返回基类智能指针 ----------
std::unique_ptr<Shape> make_shape(const std::string& type, double p1, double p2 = 0, double p3 = 0);

// ---------- 一组形状的汇总信息 ----------
struct Summary {
    double total_area;
    double total_perimeter;
    std::size_t count;
    const Shape* largest;                       // 面积最大的那个（不拥有）
};

Summary summarize(const std::vector<std::unique_ptr<Shape>>& shapes);

}  // namespace geo