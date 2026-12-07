// ============================================================
// 02_virtual.cpp —— 虚函数、动态绑定、override、虚析构（铁律）
// ============================================================
#include <iostream>
#include <memory>
#include <vector>
#include <string>

class Shape {
public:
    explicit Shape(std::string name) : name_(std::move(name)) {}

    // 铁律：基类析构必须是 virtual，否则 delete 基类指针时派生析构不会被调用
    virtual ~Shape() { std::cout << "  [析构] Shape(" << name_ << ")\n"; }

    // 纯虚函数 → 抽象类，不能实例化，只能当接口
    virtual double area() const = 0;

    // 虚函数：派生类可以覆盖，也可以不覆盖（用默认实现）
    virtual std::string describe() const { return name_ + "，面积 " + std::to_string(area()); }

    // 非虚函数：静态绑定，看指针的静态类型
    std::string name() const { return name_; }

protected:
    std::string name_;
};

class Circle : public Shape {
public:
    explicit Circle(double r) : Shape("圆"), r_(r) {}
    ~Circle() override { std::cout << "  [析构] Circle\n"; }

    double area() const override { return 3.1415926 * r_ * r_; }   // override 让编译器帮你检查签名
    std::string describe() const override
    {
        return "半径 " + std::to_string(r_) + " 的圆，面积 " + std::to_string(area());
    }
private:
    double r_;
};

class Rect : public Shape {
public:
    Rect(double w, double h) : Shape("矩形"), w_(w), h_(h) {}
    ~Rect() override { std::cout << "  [析构] Rect\n"; }
    double area() const override { return w_ * h_; }
private:
    double w_, h_;
};

// final：禁止再被继承
class Square final : public Rect {
public:
    explicit Square(double s) : Rect(s, s) {}
};

int main()
{
    std::cout << "=== 多态：一份代码处理不同形状 ===\n";
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Circle>(2.0));
    shapes.push_back(std::make_unique<Rect>(3.0, 4.0));
    shapes.push_back(std::make_unique<Square>(5.0));

    for (const auto& s : shapes)
        std::cout << "  " << s->describe() << "\n";    // 动态绑定：调各自的 describe

    std::cout << "\n=== 虚函数 vs 非虚函数 ===\n";
    Shape* p = shapes[0].get();          // 静态类型 Shape*，动态类型 Circle
    std::cout << "  p->area()     = " << p->area() << "（virtual，看动态类型）\n";
    std::cout << "  p->name()     = " << p->name() << "（非虚，看静态类型）\n";

    std::cout << "\n=== 用基类指针 delete 派生对象（正因为有虚析构才安全）===\n";
    Shape* raw = new Circle(1.0);
    delete raw;                          // 会先调 ~Circle 再调 ~Shape

    std::cout << "\n=== 如果基类析构不是 virtual 会怎样 ===\n";
    std::cout << "  只调 ~Shape，~Circle 不执行 → 派生类的资源泄漏 + UB\n";
    std::cout << "  所以：只要类可能被继承，析构就写 virtual\n";

    std::cout << "\n=== final 与 override ===\n";
    std::cout << "  override：签名写错时编译报错，救你无数次\n";
    std::cout << "  final：禁止再派生 / 禁止再覆盖，帮编译器做去虚化优化\n";
    return 0;
}