// ============================================================
// 03_design_patterns.cpp —— 单例、工厂、观察者、RAII 四个最常用的套路
// ============================================================
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <functional>
#include <algorithm>
#include <map>

// ---------- 1. 单例：全程序只有一个对象（Meyers 写法，C++11 起自带线程安全）----------
class Config {
public:
    static Config& instance()   // 想用这个唯一对象，就调用它来拿
    {
        static Config c;                    // 第一次调用时才创建，程序结束时自动销毁
        return c;   // 每次调用都返回同一个对象
    }

    void set(const std::string& k, const std::string& v) { map_[k] = v; }   // 存一项「键 → 值」
    std::string get(const std::string& k) const   // 按键取值
    {
        auto it = map_.find(k);   // 在表里查找
        return it == map_.end() ? "(未设置)" : it->second;   // 找不到就回默认文字
    }

    Config(const Config&) = delete;         // 禁止拷贝，保证全程序只有一份
    Config& operator=(const Config&) = delete;   // 也禁止赋值

private:
    Config() = default;                     // 构造函数私有：外面不能自己造，只能调 instance()
    std::map<std::string, std::string> map_;   // 用来存配置的表格
};

// ---------- 2. 工厂：给个字符串名字，就造出对应的对象 ----------
class Animal {   // 动物基类，只规定接口
public:
    virtual ~Animal() = default;
    virtual std::string speak() const = 0;   // 叫一声（子类必须实现）
    virtual std::string name() const = 0;   // 叫什么名字（子类必须实现）
};

class Dog : public Animal {   // 狗
public:
    std::string speak() const override { return "汪"; }
    std::string name() const override { return "狗"; }
};
class Cat : public Animal {   // 猫
public:
    std::string speak() const override { return "喵"; }
    std::string name() const override { return "猫"; }
};

// 工厂函数：调用方只说「我要 dog」就行，不用知道具体类怎么拼
std::unique_ptr<Animal> create_animal(const std::string& type)
{
    if (type == "dog") return std::make_unique<Dog>();   // 要狗就造狗
    if (type == "cat") return std::make_unique<Cat>();   // 要猫就造猫
    return nullptr;   // 不认识的名字，返回空指针
}

// ---------- 3. 观察者：被观察者一有变化，就通知所有关注它的人 ----------
class Observer {   // 观察者的统一接口
public:
    virtual ~Observer() = default;
    virtual void on_change(int new_value) = 0;   // 收到变化通知时要做什么
    virtual std::string id() const = 0;   // 观察者的名字
};

class Subject {   // 被观察者：存着值，值一变就通知订阅者
public:
    void subscribe(std::shared_ptr<Observer> ob) { observers_.push_back(ob); }   // 订阅
    void set(int v)   // 修改值，并通知大家
    {
        value_ = v;   // 先更新自己的值
        // 用 weak_ptr（弱引用）存储观察者，避免双方互相持有导致谁也释放不掉（循环引用）
        // 下面先清掉已经销毁的观察者（expired 为真），再逐个通知还活着的
        observers_.erase(std::remove_if(observers_.begin(), observers_.end(),
            [](const std::weak_ptr<Observer>& w) { return w.expired(); }),
            observers_.end());
        for (auto& w : observers_)   // 挨个通知
            if (auto sp = w.lock()) sp->on_change(value_);   // lock() 成功说明对象还活着
    }
    int value() const { return value_; }   // 读取当前值
private:
    int value_ = 0;   // 当前值
    std::vector<std::weak_ptr<Observer>> observers_;   // 所有订阅者（弱引用，不延长它们寿命）
};

class Printer : public Observer {   // 一个具体观察者：收到通知就打印出来
public:
    explicit Printer(std::string n) : id_(std::move(n)) {}   // 构造时保存名字
    void on_change(int v) override { std::cout << "    [" << id_ << "] 收到新值 " << v << "\n"; }
    std::string id() const override { return id_; }
private:
    std::string id_;
};

// ---------- 4. RAII：对象离开作用域时自动执行清理（作用域守卫）----------
class ScopeGuard {
public:
    explicit ScopeGuard(std::function<void()> f) : f_(std::move(f)) {}   // 存下要执行的清理动作
    ~ScopeGuard() { if (f_) f_(); }   // 析构（离开作用域）时自动执行清理
    ScopeGuard(const ScopeGuard&) = delete;   // 禁止拷贝，避免清理动作被执行多次
    ScopeGuard& operator=(const ScopeGuard&) = delete;
private:
    std::function<void()> f_;   // 保存的清理函数
};

int main()
{
    // ---------- 单例 ----------
    std::cout << "=== 单例 ===\n";
    Config::instance().set("theme", "dark");   // 写入一项配置
    std::cout << "  第一次写入 theme=dark\n";
    std::cout << "  从另一处读取 theme = " << Config::instance().get("theme") << "\n";
    // 下面比较两次拿到的对象地址：地址一样就说明是同一个对象
    std::cout << "  同一地址? " << (&Config::instance() == &Config::instance()) << "\n";

    // ---------- 工厂 ----------
    std::cout << "\n=== 工厂 ===\n";
    for (const std::string t : {"dog", "cat", "bird"}) {   // 依次试三种名字
        auto a = create_animal(t);   // 交给工厂去造
        // 造成功了就打印名字和叫声，否则提示不支持
        if (a) std::cout << "  " << t << " → " << a->name() << " 叫: " << a->speak() << "\n";
        else   std::cout << "  " << t << " → 不支持的动物\n";   // 返回空指针 = 没这种动物
    }

    // ---------- 观察者 ----------
    std::cout << "\n=== 观察者 ===\n";
    Subject subject;   // 创建一个被观察者
    {
        auto p1 = std::make_shared<Printer>("观察者1");   // 创建两个观察者
        auto p2 = std::make_shared<Printer>("观察者2");
        subject.subscribe(p1);   // 让它们订阅
        subject.subscribe(p2);
        subject.set(10);   // 改值：两个观察者都会收到通知
        subject.set(20);
        std::cout << "  --- 观察者2 出作用域被销毁 ---\n";
    }   // 花括号结束，p1、p2 两个 shared_ptr 都销毁，观察者对象随之消失
    subject.set(30);        // 此时观察者都已销毁，没人收到通知

    // ---------- RAII ----------
    std::cout << "\n=== RAII 作用域守卫 ===\n";
    {
        ScopeGuard g1([]{ std::cout << "    退出作用域：释放资源 A\n"; });   // 登记清理动作 A
        ScopeGuard g2([]{ std::cout << "    退出作用域：释放资源 B（先创建的后释放）\n"; });
        std::cout << "  作用域内正常工作\n";
    }   // 离开作用域时 g2 先析构、g1 后析构，自动执行清理（顺序和创建相反）
    std::cout << "  已退出作用域\n";

    std::cout << "\n=== 记住 ===\n"
              << "  单例：函数内 static，别写双检锁\n"
              << "  工厂：返回 unique_ptr<Base>，调用方不需要知道具体类型\n"
              << "  观察者：被观察者存 weak_ptr，避免循环引用\n"
              << "  RAII ：析构即清理，这是 C++ 最核心的资源管理思想\n";
    return 0;
}
