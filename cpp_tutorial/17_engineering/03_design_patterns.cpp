// ============================================================
// 03_design_patterns.cpp —— 单例、工厂、观察者、RAII 四个最常用模式
// ============================================================
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <functional>
#include <algorithm>
#include <map>

// ---------- 1. 单例：Meyers Singleton（C++11 起线程安全）----------
class Config {
public:
    static Config& instance()
    {
        static Config c;                    // 首次调用时构造，进程结束时析构
        return c;
    }

    void set(const std::string& k, const std::string& v) { map_[k] = v; }
    std::string get(const std::string& k) const
    {
        auto it = map_.find(k);
        return it == map_.end() ? "(未设置)" : it->second;
    }

    Config(const Config&) = delete;         // 禁止拷贝，保证唯一
    Config& operator=(const Config&) = delete;

private:
    Config() = default;                     // 构造函数私有
    std::map<std::string, std::string> map_;
};

// ---------- 2. 工厂：按字符串造对象 ----------
class Animal {
public:
    virtual ~Animal() = default;
    virtual std::string speak() const = 0;
    virtual std::string name() const = 0;
};

class Dog : public Animal {
public:
    std::string speak() const override { return "汪"; }
    std::string name() const override { return "狗"; }
};
class Cat : public Animal {
public:
    std::string speak() const override { return "喵"; }
    std::string name() const override { return "猫"; }
};

std::unique_ptr<Animal> create_animal(const std::string& type)
{
    if (type == "dog") return std::make_unique<Dog>();
    if (type == "cat") return std::make_unique<Cat>();
    return nullptr;
}

// ---------- 3. 观察者：被观察者状态变化 → 通知所有观察者 ----------
class Observer {
public:
    virtual ~Observer() = default;
    virtual void on_change(int new_value) = 0;
    virtual std::string id() const = 0;
};

class Subject {
public:
    void subscribe(std::shared_ptr<Observer> ob) { observers_.push_back(ob); }
    void set(int v)
    {
        value_ = v;
        // 遍历时用 weak_ptr：观察者销毁后自动跳过，不会访问野指针
        observers_.erase(std::remove_if(observers_.begin(), observers_.end(),
            [](const std::weak_ptr<Observer>& w) { return w.expired(); }),
            observers_.end());
        for (auto& w : observers_)
            if (auto sp = w.lock()) sp->on_change(value_);
    }
    int value() const { return value_; }
private:
    int value_ = 0;
    std::vector<std::weak_ptr<Observer>> observers_;
};

class Printer : public Observer {
public:
    explicit Printer(std::string n) : id_(std::move(n)) {}
    void on_change(int v) override { std::cout << "    [" << id_ << "] 收到新值 " << v << "\n"; }
    std::string id() const override { return id_; }
private:
    std::string id_;
};

// ---------- 4. RAII：作用域守卫 ----------
class ScopeGuard {
public:
    explicit ScopeGuard(std::function<void()> f) : f_(std::move(f)) {}
    ~ScopeGuard() { if (f_) f_(); }
    ScopeGuard(const ScopeGuard&) = delete;
    ScopeGuard& operator=(const ScopeGuard&) = delete;
private:
    std::function<void()> f_;
};

int main()
{
    // ---------- 单例 ----------
    std::cout << "=== 单例 ===\n";
    Config::instance().set("theme", "dark");
    std::cout << "  第一次写入 theme=dark\n";
    std::cout << "  从另一处读取 theme = " << Config::instance().get("theme") << "\n";
    std::cout << "  同一地址? " << (&Config::instance() == &Config::instance()) << "\n";

    // ---------- 工厂 ----------
    std::cout << "\n=== 工厂 ===\n";
    for (const std::string t : {"dog", "cat", "bird"}) {
        auto a = create_animal(t);
        if (a) std::cout << "  " << t << " → " << a->name() << " 叫: " << a->speak() << "\n";
        else   std::cout << "  " << t << " → 不支持的动物\n";
    }

    // ---------- 观察者 ----------
    std::cout << "\n=== 观察者 ===\n";
    Subject subject;
    {
        auto p1 = std::make_shared<Printer>("观察者1");
        auto p2 = std::make_shared<Printer>("观察者2");
        subject.subscribe(p1);
        subject.subscribe(p2);
        subject.set(10);
        subject.set(20);
        std::cout << "  --- 观察者2 出作用域被销毁 ---\n";
    }
    subject.set(30);        // 只剩观察者1

    // ---------- RAII ----------
    std::cout << "\n=== RAII 作用域守卫 ===\n";
    {
        ScopeGuard g1([]{ std::cout << "    退出作用域：释放资源 A\n"; });
        ScopeGuard g2([]{ std::cout << "    退出作用域：释放资源 B（先创建的后释放）\n"; });
        std::cout << "  作用域内正常工作\n";
    }
    std::cout << "  已退出作用域\n";

    std::cout << "\n=== 记住 ===\n"
              << "  单例：函数内 static，别写双检锁\n"
              << "  工厂：返回 unique_ptr<Base>，调用方不需要知道具体类型\n"
              << "  观察者：被观察者存 weak_ptr，避免循环引用\n"
              << "  RAII ：析构即清理，这是 C++ 最核心的资源管理思想\n";
    return 0;
}