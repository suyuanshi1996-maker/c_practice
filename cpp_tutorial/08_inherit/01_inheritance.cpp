// ============================================================
// 01_inheritance.cpp —— 继承基础、构造析构顺序、访问控制
// ============================================================
#include <iostream>
#include <string>

class Animal {
public:
    explicit Animal(std::string name) : name_(std::move(name))
    {
        std::cout << "  [构造] Animal(" << name_ << ")\n";
    }
    ~Animal() { std::cout << "  [析构] Animal(" << name_ << ")\n"; }   // 注意：这里暂时不是 virtual

    void eat() const { std::cout << "  " << name_ << " 在吃东西\n"; }

protected:                              // 派生类能访问，外部不能
    std::string name_;

private:
    int secret_ = 42;                   // 派生类也访问不到
};

class Dog : public Animal {             // public 继承 = is-a
public:
    // 派生类构造：必须调用基类构造，否则基类会默认构造（如果没有默认构造就编译错误）
    Dog(std::string name, std::string breed)
        : Animal(std::move(name)),      // 基类构造先执行
          breed_(std::move(breed))      // 然后才是自己成员（按声明顺序）
    {
        std::cout << "  [构造] Dog, 品种=" << breed_ << "\n";
    }

    ~Dog() { std::cout << "  [析构] Dog(" << name_ << ")\n"; }   // 派生析构先执行

    void bark() const { std::cout << "  " << name_ << "（" << breed_ << "）汪汪\n"; }

private:
    std::string breed_;
};

int main()
{
    std::cout << "=== 构造顺序：基类 → 成员 → 自己 ===\n";
    {
        Dog d("旺财", "柴犬");
        d.eat();        // 继承来的 public 成员函数
        d.bark();       // 自己的
        std::cout << "  protected 成员只能通过派生类自己的成员函数访问，外部直接 d.name_ 会编译失败\n";
    }
    std::cout << "\n=== 析构顺序：自己 → 成员 → 基类（正好相反）===\n";

    std::cout << "\n=== 对象切片（object slicing）的坑 ===\n";
    Dog d2("小黑", "中华田园");
    // Animal a = d2;      // ❌ 切掉了 Dog 的部分，只剩 Animal 子对象
    // 想要多态必须用指针或引用：Animal& r = d2;
    std::cout << "  Animal a = dog; 会把派生部分切掉，多态失效\n";

    std::cout << "\n=== 派生类能访问 protected，外部不能 ===\n";
    // d2.name_ = "x";     // ❌ 外部访问 protected 编译错误

    std::cout << "\nmain 结束\n";
    return 0;
}