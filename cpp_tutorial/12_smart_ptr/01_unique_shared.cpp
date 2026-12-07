// ============================================================
// 01_unique_shared.cpp —— unique_ptr 独占、shared_ptr 共享、move 转移
// ============================================================
#include <iostream>
#include <memory>
#include <vector>
#include <string>

struct Resource {
    std::string name;
    explicit Resource(std::string n) : name(std::move(n))
    { std::cout << "  + 创建 " << name << "\n"; }
    ~Resource() { std::cout << "  - 销毁 " << name << "\n"; }
    void use() const { std::cout << "    使用 " << name << "\n"; }
};

// 工厂函数：返回 unique_ptr，调用方获得所有权
std::unique_ptr<Resource> make_resource(const std::string& n)
{
    return std::make_unique<Resource>(n);      // 返回值优化 + move，不会有额外拷贝
}

int main()
{
    // ---------- 1. unique_ptr：独占所有权 ----------
    std::cout << "=== unique_ptr ===\n";
    {
        auto p = std::make_unique<Resource>("独占资源");
        p->use();
        // auto q = p;                  // ❌ 不能拷贝
        auto q = std::move(p);          // ✅ 转移所有权
        std::cout << "  move 之后 p 是否为空: " << (p == nullptr) << "\n";
        q->use();
    }   // q 析构 → 自动 delete

    // ---------- 2. 大小对比：unique_ptr 零开销 ----------
    std::cout << "\n=== 大小 ===\n";
    std::cout << "  sizeof(Resource*)      = " << sizeof(Resource*) << "\n";
    std::cout << "  sizeof(unique_ptr)     = " << sizeof(std::unique_ptr<Resource>) << "（和裸指针一样）\n";
    std::cout << "  sizeof(shared_ptr)     = " << sizeof(std::shared_ptr<Resource>) << "（多一个控制块指针）\n";

    // ---------- 3. 放进容器 ----------
    std::cout << "\n=== 容器里放 unique_ptr ===\n";
    std::vector<std::unique_ptr<Resource>> vec;
    vec.push_back(std::make_unique<Resource>("A"));     // 临时对象 → move
    vec.push_back(make_resource("B"));
    vec.emplace_back(std::make_unique<Resource>("C"));
    for (const auto& up : vec) up->use();

    // ---------- 4. shared_ptr：共享所有权 ----------
    std::cout << "\n=== shared_ptr ===\n";
    {
        auto s1 = std::make_shared<Resource>("共享资源");
        std::cout << "  s1 创建后 use_count = " << s1.use_count() << "\n";
        {
            auto s2 = s1;                     // 拷贝：计数 +1
            std::cout << "  s2 = s1 后 use_count = " << s1.use_count() << "\n";
            auto s3 = s2;
            std::cout << "  s3 = s2 后 use_count = " << s1.use_count() << "\n";
        }                                     // s2/s3 析构：计数 -2
        std::cout << "  块结束后 use_count = " << s1.use_count() << "\n";
        std::cout << "  最后一个 shared_ptr 销毁时才 delete 对象\n";
    }

    // ---------- 5. 多态：基类指针管理派生对象（需要虚析构）----------
    std::cout << "\n=== 多态 + 智能指针 ===\n";
    {
        std::vector<std::shared_ptr<Resource>> list;
        list.push_back(std::make_shared<Resource>("P1"));
        list.push_back(std::make_shared<Resource>("P2"));
        std::cout << "  列表大小 " << list.size() << "，第一批元素引用计数 "
                  << list[0].use_count() << "\n";
    }

    std::cout << "\n=== 总结 ===\n"
              << "  默认用 unique_ptr；确实需要共享才用 shared_ptr\n"
              << "  两者都不用你写 delete\n";
    return 0;
}