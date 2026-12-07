// ============================================================
// 01_class_basics.cpp —— 封装、构造/析构、初始化列表、const 成员
// ============================================================
#include <iostream>
#include <string>

class BankAccount {
public:
    // 构造函数：用"初始化列表"而不是在函数体里赋值
    BankAccount(std::string owner, double init)
        : owner_(std::move(owner)),      // 步骤1：成员按声明顺序初始化
          balance_(init),
          id_(++s_next_id_)
    {
        if (init < 0) throw std::invalid_argument("初始金额不能为负");  // 构造失败就抛
        std::cout << "  [构造] " << owner_ << " 账户 id=" << id_ << "\n";
    }

    ~BankAccount() { std::cout << "  [析构] " << owner_ << " 账户关闭\n"; }

    // const 成员函数：不修改对象，const 对象也能调用
    double balance() const { return balance_; }
    const std::string& owner() const { return owner_; }

    // 非 const 成员函数：会改状态
    void deposit(double amount)
    {
        if (amount <= 0) throw std::invalid_argument("存款金额必须为正");
        balance_ += amount;
    }

    bool withdraw(double amount)
    {
        if (amount <= 0 || amount > balance_) return false;
        balance_ -= amount;
        return true;
    }

private:
    std::string owner_;
    double balance_ = 0.0;
    int id_ = 0;
    static inline int s_next_id_ = 1000;   // C++17 inline 静态成员，不用在类外定义
};

int main()
{
    std::cout << "=== 创建账户 ===\n";
    BankAccount acc("张三", 100.0);

    std::cout << "\n=== 操作 ===\n";
    acc.deposit(50);
    std::cout << acc.owner() << " 存款后余额 = " << acc.balance() << "\n";

    bool ok = acc.withdraw(30);
    std::cout << "取 30 " << (ok ? "成功" : "失败") << "，余额 = " << acc.balance() << "\n";

    ok = acc.withdraw(1000);
    std::cout << "取 1000 " << (ok ? "成功" : "失败（余额不足）") << "\n";

    std::cout << "\n=== const 对象只能调 const 成员函数 ===\n";
    const BankAccount vip("李四", 999);
    std::cout << vip.owner() << " 余额 " << vip.balance() << "\n";
    // vip.deposit(1);      // ❌ 编译错误：const 对象不能调非 const 成员函数

    std::cout << "\n=== 异常：构造时参数非法 ===\n";
    try {
        BankAccount bad("王五", -5);
    } catch (const std::exception& e) {
        std::cout << "  构造失败: " << e.what() << "\n";
    }

    std::cout << "\nmain 结束，接下来自动析构\n";
    return 0;
}