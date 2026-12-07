// ============================================================
// 02_ctor_copy_move.cpp —— 拷贝/移动语义：六个特殊成员函数全演示
// ============================================================
#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Buffer {
public:
    // 普通构造
    explicit Buffer(std::size_t n, int fill = 0)
        : data_(new int[n]), size_(n)
    {
        for (std::size_t i = 0; i < n; ++i) data_[i] = fill;
        std::cout << "  [构造]     size=" << size_ << "\n";
    }

    // 析构
    ~Buffer()
    {
        delete[] data_;
        std::cout << "  [析构]     释放 size=" << size_ << "\n";
    }

    // 拷贝构造：深拷贝（每个字都是新分配的）
    Buffer(const Buffer& other)
        : data_(new int[other.size_]), size_(other.size_)
    {
        std::copy(other.data_, other.data_ + size_, data_);
        std::cout << "  [拷贝构造] size=" << size_ << "（深拷贝，O(n)）\n";
    }

    // 拷贝赋值：先处理自赋值，再释放旧资源，再拷贝
    Buffer& operator=(const Buffer& other)
    {
        std::cout << "  [拷贝赋值] size=" << other.size_ << "\n";
        if (this == &other) return *this;             // 自赋值保护，必须写
        Buffer tmp(other);                            // copy-and-swap，异常安全
        std::swap(data_, tmp.data_);
        std::swap(size_, tmp.size_);
        return *this;
    }

    // 移动构造：直接"偷"指针，把源对象置空（O(1)）
    Buffer(Buffer&& other) noexcept
        : data_(other.data_), size_(other.size_)
    {
        other.data_ = nullptr;
        other.size_ = 0;
        std::cout << "  [移动构造] size=" << size_ << "（偷指针，O(1)）\n";
    }

    // 移动赋值：同上，但要先释放自己
    Buffer& operator=(Buffer&& other) noexcept
    {
        std::cout << "  [移动赋值] size=" << other.size_ << "\n";
        if (this == &other) return *this;
        delete[] data_;
        data_ = other.data_;
        size_ = other.size_;
        other.data_ = nullptr;
        other.size_ = 0;
        return *this;
    }

    std::size_t size() const { return size_; }
    int at(std::size_t i) const { return data_[i]; }

private:
    int* data_ = nullptr;
    std::size_t size_ = 0;
};

int main()
{
    std::cout << "=== 1. 普通构造 ===\n";
    Buffer a(5, 7);

    std::cout << "\n=== 2. 拷贝构造 ===\n";
    Buffer b = a;                       // 触发拷贝构造
    std::cout << "  b.at(0)=" << b.at(0) << "  a.at(0)=" << a.at(0)
              << "  （各自独立的内存）\n";

    std::cout << "\n=== 3. 拷贝赋值 ===\n";
    Buffer c(2, 1);
    c = a;                              // 触发拷贝赋值

    std::cout << "\n=== 4. 移动构造 ===\n";
    Buffer d = std::move(a);            // a 的资源被偷走，a 变成空
    std::cout << "  移动后 d.size()=" << d.size() << "  a.size()=" << a.size() << "\n";

    std::cout << "\n=== 5. 移动赋值 ===\n";
    Buffer e(3, 9);
    e = std::move(d);

    std::cout << "\n=== 6. 放进容器时的行为 ===\n";
    std::vector<Buffer> vec;
    vec.reserve(4);
    std::cout << "  push_back 临时对象（走移动）：\n";
    vec.push_back(Buffer(2, 5));        // 临时对象 → 移动构造
    std::cout << "  emplace_back 直接构造（连移动都省了）：\n";
    vec.emplace_back(2, 6);             // 原地构造

    std::cout << "\n=== 7. 移动后的对象还能安全析构 ===\n";
    std::cout << "  移动后源对象 data_=nullptr，delete[] nullptr 是合法的空操作\n";

    std::cout << "\nmain 结束，按逆序析构\n";
    return 0;
}