// ============================================================
// 01_pointer_basics.cpp —— 指针是什么、怎么取值、指针加减、空指针
// ============================================================
#include <iostream>
#include <cstddef>   // size_t、nullptr 相关定义

int main()
{
    // ---------- 1. 指针里存的是一个内存地址 ----------
    int x = 42;
    int* p = &x;                    // & 是「取地址」，把 x 的地址存进指针 p

    std::cout << "x 的值      : " << x << "\n";
    std::cout << "x 的地址    : " << p << "\n";   // 指针 p 里装的就是 x 的地址
    std::cout << "p 解引用 *p : " << *p << "\n";   // * 是「顺着地址找过去」，拿到里面的值
    std::cout << "*p = 100 之后\n";
    *p = 100;                       // 顺着地址改值，改的就是 x 本人
    std::cout << "x = " << x << "（被改了）\n";

    // ---------- 2. 指针占多大和你指的类型无关 ----------
    std::cout << "\nsizeof(int*)    = " << sizeof(int*) << "\n";
    std::cout << "sizeof(double*) = " << sizeof(double*) << "\n";
    std::cout << "sizeof(char*)   = " << sizeof(char*) << "\n";   // 存地址而已，大小都一样

    // ---------- 3. 指针算术：加 1 是跳到下一个元素，不是加 1 个字节 ----------
    int arr[5] = {10, 20, 30, 40, 50};
    int* q = arr;                   // 数组名会自动变成指向第一个元素的指针

    std::cout << "\n遍历（用指针算术）: ";
    for (int i = 0; i < 5; ++i)
        std::cout << *(q + i) << " ";      // 等价于 q[i]，取第 i 个元素
    std::cout << "\n";

    std::cout << "q    = " << q << "\n";
    // q+1 指向下一个 int，所以地址差了 sizeof(int) 个字节
    std::cout << "q+1  = " << (q + 1) << "  （地址差 "
              << (reinterpret_cast<char*>(q + 1) - reinterpret_cast<char*>(q))
              << " 字节 = sizeof(int)）\n";

    // 同一数组里的两个指针相减 = 中间隔了多少个元素；不同数组的指针相减是未定义行为
    int* last = &arr[4];
    std::cout << "last - q = " << (last - q) << "（元素个数，不是字节数）\n";

    // ---------- 4. 空指针：不指向任何地方 ----------
    int* np = nullptr;
    std::cout << "\n空指针 nullptr 判断: " << (np == nullptr) << "\n";
    if (!np) std::cout << "  !np 也能判断空（但语义上 nullptr 更清晰）\n";

    // ---------- 5. 指针的指针：存「指针的地址」 ----------
    int** pp = &p;
    std::cout << "\n**pp = " << **pp << "（两层解引用回到原值）\n";

    // ---------- 6. void*：万能指针，不知道自己指什么类型，用前必须转回来 ----------
    void* vp = &x;
    int* back = static_cast<int*>(vp);   // 显式转回 int* 才能用
    std::cout << "*static_cast<int*>(vp) = " << *back << "\n";

    // ---------- 7. 常见坑：解引用野指针（指向乱七八糟地址的指针）----------
    // int* bad = reinterpret_cast<int*>(0x1234);  // 千万别这么写：这个地址并不属于你
    // std::cout << *bad;                          // 访问它通常会直接崩溃（段错误）
    std::cout << "\n（野指针解引用会直接段错误，这里只写注释不执行）\n";
    return 0;
}
