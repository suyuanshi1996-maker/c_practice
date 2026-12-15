// ============================================================
// 01_class_basics.cpp —— 类的入门：把数据和操作包在一起、构造/析构、const 成员
// ============================================================
#include <iostream>   // 输入输出工具箱，std::cout 在这里
#include <string>     // 字符串工具箱，std::string 在这里

// BankAccount：银行账户。类就是「一份数据 + 操作这份数据的函数」打包成的模板
class BankAccount {
public:
    // 构造函数：创建对象时自动执行，负责把成员变量准备好
    // 冒号后面这种写法叫「初始化列表」，在进入函数体之前就把成员初始化好，比进函数体后再赋值高效
    BankAccount(std::string owner, double init)
        : owner_(std::move(owner)),      // 第 1 步：成员按「在类里声明的先后顺序」初始化
          balance_(init),                // 初始余额
          id_(++s_next_id_)              // 账号：从 1000 开始，每新建一个账户就加 1
    {
        // 初始金额是负数就不合法，直接抛异常，别让对象建出来
        if (init < 0) throw std::invalid_argument("初始金额不能为负");
        std::cout << "  [构造] " << owner_ << " 账户 id=" << id_ << "\n";
    }

    ~BankAccount() { std::cout << "  [析构] " << owner_ << " 账户关闭\n"; }   // 对象销毁时自动执行

    // const 成员函数：承诺不修改对象；const 对象也只能调用这种函数
    double balance() const { return balance_; }   // 查余额，不改任何东西
    const std::string& owner() const { return owner_; }   // 返回户名（引用，不复制）

    // 非 const 成员函数：会修改账户状态
    void deposit(double amount)
    {
        if (amount <= 0) throw std::invalid_argument("存款金额必须为正");   // 金额不对就报错
        balance_ += amount;   // 余额加上存款
    }

    bool withdraw(double amount)
    {
        if (amount <= 0 || amount > balance_) return false;   // 金额非法或余额不足，取钱失败
        balance_ -= amount;   // 余额减去取走的钱
        return true;          // 取钱成功
    }

private:
    std::string owner_;     // 户名
    double balance_ = 0.0;  // 余额
    int id_ = 0;            // 账号
    // 所有账户共用的计数器，决定下一个账号是多少；C++17 的 inline 写法不用在类外再定义
    static inline int s_next_id_ = 1000;
};

int main()
{
    std::cout << "=== 创建账户 ===\n";
    BankAccount acc("张三", 100.0);   // 创建一个账户对象，构造函数的代码会自动跑一遍

    std::cout << "\n=== 操作 ===\n";
    acc.deposit(50);   // 存 50 元
    std::cout << acc.owner() << " 存款后余额 = " << acc.balance() << "\n";

    bool ok = acc.withdraw(30);   // 取 30 元，ok 表示有没有成功
    std::cout << "取 30 " << (ok ? "成功" : "失败") << "，余额 = " << acc.balance() << "\n";

    ok = acc.withdraw(1000);   // 再取 1000 元：余额不够，应该失败
    std::cout << "取 1000 " << (ok ? "成功" : "失败（余额不足）") << "\n";

    std::cout << "\n=== const 对象只能调 const 成员函数 ===\n";
    const BankAccount vip("李四", 999);   // const 对象：创建后不允许修改
    std::cout << vip.owner() << " 余额 " << vip.balance() << "\n";
    // vip.deposit(1);      // ❌ 编译错误：const 对象不能调非 const 成员函数

    std::cout << "\n=== 异常：构造时参数非法 ===\n";
    try {   // try 里的代码抛异常时，会跳到 catch 里处理
        BankAccount bad("王五", -5);   // 初始金额是负数，构造函数会抛异常，对象建不出来
    } catch (const std::exception& e) {   // 接住异常对象 e
        std::cout << "  构造失败: " << e.what() << "\n";   // what() 是异常自带的错误说明
    }

    std::cout << "\nmain 结束，接下来自动析构\n";   // acc 和 vip 离开作用域，自动调用析构函数
    return 0;
}
