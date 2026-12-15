// ============================================================
// shape.cpp —— shape.h 里声明的函数，在这里写出具体实现
// ============================================================
#include "shape.h"                 // 先包含自己的头文件，能第一时间发现头文件缺东西

#include <cmath>                   // 提供 std::sqrt（开平方）
#include <sstream>                 // 提供 std::ostringstream（往字符串里拼接内容）
#include <stdexcept>               // 提供 std::invalid_argument 等异常类型

namespace geo {

// ---------- Shape 的通用实现 ----------
std::string Shape::describe() const   // 拼出「名字 面积=… 周长=…」这样一段文字
{
    std::ostringstream oss;   // 像用 cout 一样拼接文字，但结果是写进内存
    oss.setf(std::ios::fixed);   // 小数用固定格式显示
    oss.precision(3);   // 保留 3 位小数
    oss << name() << " 面积=" << area() << " 周长=" << perimeter();   // 名字和数值由子类提供
    return oss.str();   // 把拼好的内容转成 std::string 返回
}

// ---------- Circle（圆）----------
Circle::Circle(double r) : r_(r)   // 创建圆时，先把半径存进成员 r_
{
    if (r <= 0) throw std::invalid_argument("半径必须为正");   // 半径不合法就抛异常
}

double Circle::area() const { return 3.14159265358979 * r_ * r_; }   // 面积 = π r²
double Circle::perimeter() const { return 2 * 3.14159265358979 * r_; }   // 周长 = 2πr
std::string Circle::name() const { return "圆"; }

// ---------- Rect（矩形）----------
Rect::Rect(double w, double h) : w_(w), h_(h)   // 存下宽和高
{
    if (w <= 0 || h <= 0) throw std::invalid_argument("边长必须为正");   // 边长不是正数就报错
}

double Rect::area() const { return w_ * h_; }   // 面积 = 宽 × 高
double Rect::perimeter() const { return 2 * (w_ + h_); }   // 周长 = 2 × (宽 + 高)
std::string Rect::name() const { return "矩形"; }

// ---------- Triangle（三角形）----------
Triangle::Triangle(double a, double b, double c) : a_(a), b_(b), c_(c)   // 存下三条边
{
    if (a <= 0 || b <= 0 || c <= 0) throw std::invalid_argument("边长必须为正");   // 边长须为正
    // 下面这行：任意两边之和必须大于第三边，否则根本拼不成三角形
    if (a + b <= c || a + c <= b || b + c <= a) throw std::invalid_argument("不满足三角形不等式");
}

double Triangle::area() const
{
    double s = (a_ + b_ + c_) / 2.0;            // 半周长（海伦公式要用）
    return std::sqrt(s * (s - a_) * (s - b_) * (s - c_));   // 海伦公式算面积
}
double Triangle::perimeter() const { return a_ + b_ + c_; }   // 周长 = 三边之和
std::string Triangle::name() const { return "三角形"; }

// ---------- 工厂函数：给个名字就造出对应形状 ----------
std::unique_ptr<Shape> make_shape(const std::string& type, double p1, double p2, double p3)
{
    // 返回的智能指针类型是基类 Shape，实际装的是具体子类对象
    if (type == "circle")   return std::make_unique<Circle>(p1);   // 造圆，p1 当半径
    if (type == "rect")     return std::make_unique<Rect>(p1, p2);   // 造矩形，p1、p2 当宽高
    if (type == "triangle") return std::make_unique<Triangle>(p1, p2, p3);   // 三边是 p1、p2、p3
    throw std::invalid_argument("未知形状: " + type);   // 名字都不认识，抛异常
}

// ---------- 汇总：统计个数、总面积、总周长，并记住面积最大的那个 ----------
Summary summarize(const std::vector<std::unique_ptr<Shape>>& shapes)
{
    Summary s{0.0, 0.0, 0, nullptr};   // 初始值：数值全是 0，最大者为空
    for (const auto& sp : shapes) {
        if (!sp) continue;   // 空指针就跳过，防止访问空对象
        s.total_area += sp->area();   // 累加面积
        s.total_perimeter += sp->perimeter();   // 累加周长
        ++s.count;   // 个数加 1
        if (s.largest == nullptr || sp->area() > s.largest->area())
            s.largest = sp.get();               // 只记地址，不负责释放（不拥有它）
    }
    return s;   // 把统计结果交回去
}

}  // namespace geo
