// ============================================================
// 02_virtual.cpp —— 虚函数与多态：同一个接口，不同子类各干各的；还有虚析构铁律
// ============================================================
#include <iostream>   // 输入输出工具箱，std::cout 在这里
#include <memory>     // 智能指针，std::unique_ptr 在这里
#include <vector>     // 能自动变长的数组 std::vector
#include <string>     // 字符串工具箱，std::string 在这里

// Shape：形状基类，相当于一份「合同」——子类必须实现 area()
class Shape {
public:
    explicit Shape(std::string name) : name_(std::move(name)) {}   // 构造：记住形状名字

    // 铁律：基类析构函数必须加 virtual。否则用基类指针 delete 子类对象时，子类的析构不会被调用
    virtual ~Shape() { std::cout << "  [析构] Shape(" << name_ << ")\n"; }

    // 纯虚函数（后面写 = 0）：子类必须自己实现；有它的类叫「抽象类」，不能直接创建对象
    virtual double area() const = 0;

    // 普通虚函数：子类可以覆盖成自己的版本，也可以不覆盖、直接用这里的默认实现
    virtual std::string describe() const { return name_ + "，面积 " + std::to_string(area()); }

    // 非虚函数：不看对象实际是谁，只看指针/变量声明的类型（静态绑定）
    std::string name() const { return name_; }

protected:
    std::string name_;   // 形状名字，子类能直接用
};

class Circle : public Shape {
public:
    explicit Circle(double r) : Shape("圆"), r_(r) {}   // 先构造父类，再存半径
    ~Circle() override { std::cout << "  [析构] Circle\n"; }

    // override 写在函数后面：告诉编译器「我在覆盖父类的函数」，名字或参数写错会直接编译报错
    double area() const override { return 3.1415926 * r_ * r_; }
    std::string describe() const override   // 覆盖父类的默认描述，换成圆自己的说法
    {
        return "半径 " + std::to_string(r_) + " 的圆，面积 " + std::to_string(area());
    }
private:
    double r_;   // 半径
};

class Rect : public Shape {
public:
    Rect(double w, double h) : Shape("矩形"), w_(w), h_(h) {}   // 宽 w、高 h
    ~Rect() override { std::cout << "  [析构] Rect\n"; }
    double area() const override { return w_ * h_; }   // 矩形面积 = 宽 × 高
private:
    double w_, h_;   // 宽和高
};

// final：这个类不许再被继承（后面的类不能写 : public Square）
class Square final : public Rect {
public:
    explicit Square(double s) : Rect(s, s) {}   // 正方形：宽和高都传 s
};

int main()
{
    std::cout << "=== 多态：一份代码处理不同形状 ===\n";
    std::vector<std::unique_ptr<Shape>> shapes;   // 用基类智能指针装各种形状，这是多态的关键
    shapes.push_back(std::make_unique<Circle>(2.0));   // 塞进一个圆
    shapes.push_back(std::make_unique<Rect>(3.0, 4.0));   // 塞进一个矩形
    shapes.push_back(std::make_unique<Square>(5.0));   // 塞进一个正方形

    // 动态绑定：虽然 s 声明的是 Shape 指针，但调 describe() 时看的是它实际指向的子类
    for (const auto& s : shapes)
        std::cout << "  " << s->describe() << "\n";

    std::cout << "\n=== 虚函数 vs 非虚函数 ===\n";
    // p 声明的类型是 Shape*（静态类型），但它实际指向的对象是 Circle（动态类型）
    Shape* p = shapes[0].get();          // 取回第一个形状（其实是圆）的裸指针
    std::cout << "  p->area()     = " << p->area() << "（virtual，看动态类型）\n";
    std::cout << "  p->name()     = " << p->name() << "（非虚，看静态类型）\n";

    std::cout << "\n=== 用基类指针 delete 派生对象（正因为有虚析构才安全）===\n";
    Shape* raw = new Circle(1.0);   // 用基类指针指向一个子类对象
    delete raw;                     // 因为有 virtual 析构：先调 ~Circle，再调 ~Shape

    std::cout << "\n=== 如果基类析构不是 virtual 会怎样 ===\n";
    std::cout << "  只调 ~Shape，~Circle 不执行 → 派生类的资源泄漏 + UB\n";
    std::cout << "  所以：只要类可能被继承，析构就写 virtual\n";

    std::cout << "\n=== final 与 override ===\n";
    std::cout << "  override：签名写错时编译报错，救你无数次\n";
    std::cout << "  final：禁止再派生 / 禁止再覆盖，帮编译器做去虚化优化\n";
    return 0;
}
