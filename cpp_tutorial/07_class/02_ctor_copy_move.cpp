// ============================================================
// 02_ctor_copy_move.cpp —— 对象的复制与搬家：拷贝/移动，以及六个「特殊成员函数」
// ============================================================
#include <iostream>   // 输入输出工具箱，std::cout 在这里
#include <string>     // 字符串工具箱
#include <utility>    // std::move、std::swap 在这里
#include <vector>     // 能自动变长的数组 std::vector

// Buffer：自己管理一块堆内存（用 new 申请、delete 释放）
// 用它来观察对象复制（拷贝）和搬家（移动）时，内存到底发生了什么
class Buffer {
public:
    // 普通构造：申请 n 个 int 大小的内存，并且每个格子都填成 fill
    explicit Buffer(std::size_t n, int fill = 0)   // explicit：禁止编译器偷偷做自动类型转换
        : data_(new int[n]), size_(n)
    {
        for (std::size_t i = 0; i < n; ++i) data_[i] = fill;   // 把每个格子都填上 fill
        std::cout << "  [构造]     size=" << size_ << "\n";
    }

    // 析构：对象销毁时自动释放内存
    ~Buffer()
    {
        delete[] data_;   // 释放 new[] 申请出来的数组
        std::cout << "  [析构]     释放 size=" << size_ << "\n";
    }

    // 拷贝构造：照着已有对象复制出一个新对象（深拷贝：新对象有自己独立的一份内存）
    Buffer(const Buffer& other)
        : data_(new int[other.size_]), size_(other.size_)   // 重新申请一块一样大的内存
    {
        std::copy(other.data_, other.data_ + size_, data_);   // 把 other 里的内容逐个复制过来
        // O(n)：耗时和元素个数成正比
        std::cout << "  [拷贝构造] size=" << size_ << "（深拷贝，O(n)）\n";
    }

    // 拷贝赋值：已经存在的对象，用另一个对象的值覆盖自己（写 c = a 时走这里）
    Buffer& operator=(const Buffer& other)
    {
        std::cout << "  [拷贝赋值] size=" << other.size_ << "\n";
        if (this == &other) return *this;   // 自己给自己赋值：直接返回，不用折腾
        Buffer tmp(other);                  // copy-and-swap 技巧：先做副本再交换，出异常也安全
        std::swap(data_, tmp.data_);
        std::swap(size_, tmp.size_);
        return *this;
    }

    // 移动构造：把 other 的指针「偷」过来，再把 other 清空（O(1)，不用复制元素）
    Buffer(Buffer&& other) noexcept   // noexcept：向编译器保证这个函数不会抛异常
        : data_(other.data_), size_(other.size_)   // 直接接过对方的内存地址和大小
    {
        other.data_ = nullptr;   // 把对方的指针置空，免得两个对象都想释放同一块内存
        other.size_ = 0;         // 对方的长度清零
        std::cout << "  [移动构造] size=" << size_ << "（偷指针，O(1)）\n";
    }

    // 移动赋值：已存在的对象，把另一个对象的资源「偷」过来（要先释放自己原来的资源）
    Buffer& operator=(Buffer&& other) noexcept
    {
        std::cout << "  [移动赋值] size=" << other.size_ << "\n";
        if (this == &other) return *this;   // 自己搬给自己：直接返回
        delete[] data_;                     // 先释放自己原来占的内存，不然就泄漏了
        data_ = other.data_;                // 接过对方的内存
        size_ = other.size_;                // 接过对方的大小
        other.data_ = nullptr;              // 把对方指针置空
        other.size_ = 0;                    // 把对方长度清零
        return *this;
    }

    std::size_t size() const { return size_; }        // 返回元素个数
    int at(std::size_t i) const { return data_[i]; }  // 返回第 i 个元素（不做越界检查）

private:
    int* data_ = nullptr;     // 指向堆内存里那块 int 数组的指针
    std::size_t size_ = 0;    // 数组里有几个元素
};

int main()
{
    std::cout << "=== 1. 普通构造 ===\n";
    Buffer a(5, 7);   // 造一个能装 5 个 int、每个值都是 7 的 Buffer

    std::cout << "\n=== 2. 拷贝构造 ===\n";
    Buffer b = a;   // 拷贝构造：照着 a 复制出一份给 b（各有各的独立内存）
    // b 和 a 各有一块独立内存，改其中一个不会影响另一个
    std::cout << "  b.at(0)=" << b.at(0) << "  a.at(0)=" << a.at(0)
              << "  （各自独立的内存）\n";

    std::cout << "\n=== 3. 拷贝赋值 ===\n";
    Buffer c(2, 1);   // 先造一个有 2 个元素的 c
    c = a;            // 拷贝赋值：把 a 的内容复制进 c，c 原来那块内存会被释放

    std::cout << "\n=== 4. 移动构造 ===\n";
    // std::move(a) 本身不搬任何东西，只是标记「a 可以被搬空」
    Buffer d = std::move(a);            // 移动构造：d 接过 a 的内存，a 变空
    std::cout << "  移动后 d.size()=" << d.size() << "  a.size()=" << a.size() << "\n";

    std::cout << "\n=== 5. 移动赋值 ===\n";
    Buffer e(3, 9);
    e = std::move(d);   // 移动赋值：e 先释放自己的内存，再接过 d 的内存

    std::cout << "\n=== 6. 放进容器时的行为 ===\n";
    std::vector<Buffer> vec;   // vector 是自动变长的数组，里面装的是 Buffer 对象
    vec.reserve(4);            // 先预留 4 个位置，避免后面扩容时来回搬元素
    std::cout << "  push_back 临时对象（走移动）：\n";
    vec.push_back(Buffer(2, 5));        // 临时对象用完就扔，所以直接移动不拷贝
    std::cout << "  emplace_back 直接构造（连移动都省了）：\n";
    vec.emplace_back(2, 6);             // 直接在容器里原地造对象，连移动都省了

    std::cout << "\n=== 7. 移动后的对象还能安全析构 ===\n";
    std::cout << "  移动后源对象 data_=nullptr，delete[] nullptr 是合法的空操作\n";

    std::cout << "\nmain 结束，按逆序析构\n";   // 后定义的对象先销毁
    return 0;
}
