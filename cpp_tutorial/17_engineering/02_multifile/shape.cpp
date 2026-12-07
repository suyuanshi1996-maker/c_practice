// ============================================================
// shape.cpp —— shape.h 里所有声明的实现
// ============================================================
#include "shape.h"                 // 自己的头文件永远放第一位，能立刻发现头文件不自足

#include <cmath>                   // std::sqrt
#include <sstream>
#include <stdexcept>

namespace geo {

// ---------- Shape 的通用实现 ----------
std::string Shape::describe() const
{
    std::ostringstream oss;
    oss.setf(std::ios::fixed);
    oss.precision(3);
    oss << name() << " 面积=" << area() << " 周长=" << perimeter();
    return oss.str();
}

// ---------- Circle ----------
Circle::Circle(double r) : r_(r)
{
    if (r <= 0) throw std::invalid_argument("半径必须为正");
}

double Circle::area() const { return 3.14159265358979 * r_ * r_; }
double Circle::perimeter() const { return 2 * 3.14159265358979 * r_; }
std::string Circle::name() const { return "圆"; }

// ---------- Rect ----------
Rect::Rect(double w, double h) : w_(w), h_(h)
{
    if (w <= 0 || h <= 0) throw std::invalid_argument("边长必须为正");
}

double Rect::area() const { return w_ * h_; }
double Rect::perimeter() const { return 2 * (w_ + h_); }
std::string Rect::name() const { return "矩形"; }

// ---------- Triangle ----------
Triangle::Triangle(double a, double b, double c) : a_(a), b_(b), c_(c)
{
    if (a <= 0 || b <= 0 || c <= 0) throw std::invalid_argument("边长必须为正");
    if (a + b <= c || a + c <= b || b + c <= a) throw std::invalid_argument("不满足三角形不等式");
}

double Triangle::area() const
{
    double s = (a_ + b_ + c_) / 2.0;            // 海伦公式
    return std::sqrt(s * (s - a_) * (s - b_) * (s - c_));
}
double Triangle::perimeter() const { return a_ + b_ + c_; }
std::string Triangle::name() const { return "三角形"; }

// ---------- 工厂 ----------
std::unique_ptr<Shape> make_shape(const std::string& type, double p1, double p2, double p3)
{
    if (type == "circle")   return std::make_unique<Circle>(p1);
    if (type == "rect")     return std::make_unique<Rect>(p1, p2);
    if (type == "triangle") return std::make_unique<Triangle>(p1, p2, p3);
    throw std::invalid_argument("未知形状: " + type);
}

// ---------- 汇总 ----------
Summary summarize(const std::vector<std::unique_ptr<Shape>>& shapes)
{
    Summary s{0.0, 0.0, 0, nullptr};
    for (const auto& sp : shapes) {
        if (!sp) continue;
        s.total_area += sp->area();
        s.total_perimeter += sp->perimeter();
        ++s.count;
        if (s.largest == nullptr || sp->area() > s.largest->area())
            s.largest = sp.get();               // 只观察，不拥有
    }
    return s;
}

}  // namespace geo