// ============================================================
// 01_inheritance.cpp —— 继承入门：复用已有的类、构造/析构顺序、访问权限
// ============================================================
#include <iostream>   // 输入输出工具箱，std::cout 在这里
#include <string>     // 字符串工具箱，std::string 在这里

// Animal：动物基类（父类），把「所有动物都有的东西」放在这里
class Animal {
public:
    explicit Animal(std::string name) : name_(std::move(name))   // 构造：给动物起个名字
    {
        std::cout << "  [构造] Animal(" << name_ << ")\n";
    }
    ~Animal() { std::cout << "  [析构] Animal(" << name_ << ")\n"; }   // 注意：这里暂时没加 virtual

    void eat() const { std::cout << "  " << name_ << " 在吃东西\n"; }   // 所有动物都会吃

protected:   // protected：自己和子类能用，类外面的人不能用
    std::string name_;

private:
    int secret_ = 42;   // private：只有 Animal 自己能用，子类也碰不到
};

// Dog 继承 Animal：public 继承表示「Dog 是一种 Animal」（is-a 关系）
class Dog : public Animal {
public:
    // 子类构造函数：必须先把父类部分构造好，再构造自己的成员
    // 如果父类没有默认构造函数，就必须像下面这样显式调用 Animal(...)
    Dog(std::string name, std::string breed)
        : Animal(std::move(name)),      // 先执行父类的构造函数
          breed_(std::move(breed))      // 再初始化自己的成员（按声明的先后顺序）
    {
        std::cout << "  [构造] Dog, 品种=" << breed_ << "\n";
    }

    ~Dog() { std::cout << "  [析构] Dog(" << name_ << ")\n"; }   // 子类先析构，然后自动调父类析构

    // 狗自己的技能：叫一声
    void bark() const { std::cout << "  " << name_ << "（" << breed_ << "）汪汪\n"; }

private:
    std::string breed_;   // 品种
};

int main()
{
    std::cout << "=== 构造顺序：基类 → 成员 → 自己 ===\n";
    {
        Dog d("旺财", "柴犬");   // 创建 Dog：先构造 Animal，再构造 Dog 自己
        d.eat();        // 用从父类继承来的函数
        d.bark();       // 用自己新增的函数
        // name_ 是 protected 成员：类外面的代码不能直接 d.name_ 访问，只能通过子类成员函数用
        std::cout << "  protected 成员只能通过派生类自己的成员函数访问，外部直接 d.name_ 会编译失败\n";
    }
    std::cout << "\n=== 析构顺序：自己 → 成员 → 基类（正好相反）===\n";

    std::cout << "\n=== 对象切片（object slicing）的坑 ===\n";
    Dog d2("小黑", "中华田园");
    // Animal a = d2;      // ❌ 编译能过，但 Dog 独有的部分被切掉，只剩 Animal 那部分
    // 想要「多态」（同一个变量表现不同子类的行为），必须用指针或引用：Animal& r = d2;
    std::cout << "  Animal a = dog; 会把派生部分切掉，多态失效\n";

    std::cout << "\n=== 派生类能访问 protected，外部不能 ===\n";
    // d2.name_ = "x";     // ❌ 在类外面访问 protected 成员，编译报错

    std::cout << "\nmain 结束\n";
    return 0;
}
