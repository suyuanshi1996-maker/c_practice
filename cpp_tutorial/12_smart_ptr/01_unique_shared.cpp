// ============================================================
// 01_unique_shared.cpp —— unique_ptr 独占、shared_ptr 共享、move 转移所有权
// ============================================================
#include <iostream>   // 输入输出工具箱
#include <memory>     // 智能指针：unique_ptr / shared_ptr / make_unique 等
#include <vector>     // 动态数组
#include <string>     // 字符串

// Resource 是模拟「资源」的小对象：创建和销毁时都打印一句话，方便观察
struct Resource {
    std::string name;
    // explicit 表示构造时必须明确写出类型，防止悄悄发生类型转换
    explicit Resource(std::string n) : name(std::move(n))
    { std::cout << "  + 创建 " << name << "\n"; }
    ~Resource() { std::cout << "  - 销毁 " << name << "\n"; }   // 对象销毁时自动执行
    void use() const { std::cout << "    使用 " << name << "\n"; }   // 模拟用一下资源
};

// 工厂函数：造一个资源并交出所有权（谁拿到 unique_ptr，谁负责它的一生）
std::unique_ptr<Resource> make_resource(const std::string& n)
{
    return std::make_unique<Resource>(n);   // 直接造好返回，不会有额外拷贝
}

int main()
{
    // ---------- 1. unique_ptr：独占所有权，同一时间只能有一个主人 ----------
    std::cout << "=== unique_ptr ===\n";
    {
        auto p = std::make_unique<Resource>("独占资源");   // 创建资源，p 是唯一主人
        p->use();   // 像普通指针一样用 -> 调成员函数
        // auto q = p;                  // ❌ 不能拷贝
        auto q = std::move(p);   // ✅ 把所有权「搬」给 q，p 变成空
        std::cout << "  move 之后 p 是否为空: " << (p == nullptr) << "\n";
        q->use();
    }   // 出了大括号 q 自动销毁，资源跟着自动释放，不用手写 delete

    // ---------- 2. 大小对比：unique_ptr 和裸指针一样大，没有额外开销 ----------
    std::cout << "\n=== 大小 ===\n";
    std::cout << "  sizeof(Resource*)      = " << sizeof(Resource*) << "\n";
    std::cout << "  sizeof(unique_ptr)     = " << sizeof(std::unique_ptr<Resource>) << "（和裸指针一样）\n";
    // shared_ptr 要多记一份「有几个人共享」的计数，所以占两个指针那么大
    std::cout << "  sizeof(shared_ptr)     = " << sizeof(std::shared_ptr<Resource>) << "（多一个控制块指针）\n";

    // ---------- 3. 把 unique_ptr 放进容器里 ----------
    std::cout << "\n=== 容器里放 unique_ptr ===\n";
    std::vector<std::unique_ptr<Resource>> vec;
    vec.push_back(std::make_unique<Resource>("A"));   // 临时对象直接 move 进去
    vec.push_back(make_resource("B"));   // 工厂返回的 unique_ptr 也是 move 进去
    vec.emplace_back(std::make_unique<Resource>("C"));   // 原地构造，少一步移动
    for (const auto& up : vec) up->use();   // 遍历容器，挨个用一下

    // ---------- 4. shared_ptr：一起拥有，内部有个计数器 ----------
    std::cout << "\n=== shared_ptr ===\n";
    {
        auto s1 = std::make_shared<Resource>("共享资源");
        std::cout << "  s1 创建后 use_count = " << s1.use_count() << "\n";   // 当前有几个主人
        {
            // 每多一个 shared_ptr 指着它，计数就 +1；每销毁一个，计数就 -1
            auto s2 = s1;                     // 拷贝：多了一个主人，计数 +1
            std::cout << "  s2 = s1 后 use_count = " << s1.use_count() << "\n";
            auto s3 = s2;
            std::cout << "  s3 = s2 后 use_count = " << s1.use_count() << "\n";
        }                                     // s2/s3 析构：计数 -2
        std::cout << "  块结束后 use_count = " << s1.use_count() << "\n";
        std::cout << "  最后一个 shared_ptr 销毁时才 delete 对象\n";
    }

    // ---------- 5. 多态：用基类智能指针管派生对象（基类要有虚析构） ----------
    std::cout << "\n=== 多态 + 智能指针 ===\n";
    {
        std::vector<std::shared_ptr<Resource>> list;
        list.push_back(std::make_shared<Resource>("P1"));
        list.push_back(std::make_shared<Resource>("P2"));
        std::cout << "  列表大小 " << list.size() << "，第一批元素引用计数 "
                  << list[0].use_count() << "\n";   // 只有一个主人，所以是 1
    }

    std::cout << "\n=== 总结 ===\n"
              << "  默认用 unique_ptr；确实需要共享才用 shared_ptr\n"
              << "  两者都不用你写 delete\n";
    return 0;
}
