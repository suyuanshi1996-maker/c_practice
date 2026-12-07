// ============================================================
// 01_pointer_basics.cpp —— 指针的本质、解引用、指针算术、空指针
// ============================================================
#include <iostream>
#include <cstddef>

int main()
{
    // ---------- 1. 指针存的是地址 ----------
    int x = 42;
    int* p = &x;                    // & 取地址

    std::cout << "x 的值      : " << x << "\n";
    std::cout << "x 的地址    : " << p << "\n";
    std::cout << "p 解引用 *p : " << *p << "\n";
    std::cout << "*p = 100 之后\n";
    *p = 100;                       // 通过指针改原变量
    std::cout << "x = " << x << "（被改了）\n";

    // ---------- 2. 指针的大小与类型无关 ----------
    std::cout << "\nsizeof(int*)    = " << sizeof(int*) << "\n";
    std::cout << "sizeof(double*) = " << sizeof(double*) << "\n";
    std::cout << "sizeof(char*)   = " << sizeof(char*) << "\n";

    // ---------- 3. 指针算术：按元素大小前进 ----------
    int arr[5] = {10, 20, 30, 40, 50};
    int* q = arr;                   // 数组名退化成首元素地址

    std::cout << "\n遍历（用指针算术）: ";
    for (int i = 0; i < 5; ++i)
        std::cout << *(q + i) << " ";      // 等价于 q[i]
    std::cout << "\n";

    std::cout << "q    = " << q << "\n";
    std::cout << "q+1  = " << (q + 1) << "  （地址差 "
              << (reinterpret_cast<char*>(q + 1) - reinterpret_cast<char*>(q))
              << " 字节 = sizeof(int)）\n";

    // 两个同数组内的指针相减 = 元素个数，这是合法的；不同数组相减是 UB
    int* last = &arr[4];
    std::cout << "last - q = " << (last - q) << "（元素个数，不是字节数）\n";

    // ---------- 4. 空指针与判断 ----------
    int* np = nullptr;
    std::cout << "\n空指针 nullptr 判断: " << (np == nullptr) << "\n";
    if (!np) std::cout << "  !np 也能判断空（但语义上 nullptr 更清晰）\n";

    // ---------- 5. 指针的指针 ----------
    int** pp = &p;
    std::cout << "\n**pp = " << **pp << "（两层解引用回到原值）\n";

    // ---------- 6. void* 与类型转换 ----------
    void* vp = &x;
    int* back = static_cast<int*>(vp);   // 需要显式转回来
    std::cout << "*static_cast<int*>(vp) = " << *back << "\n";

    // ---------- 7. 常见 UB：解引用野指针 ----------
    // int* bad = reinterpret_cast<int*>(0x1234);  // 千万别这么写
    // std::cout << *bad;                          // 段错误
    std::cout << "\n（野指针解引用会直接段错误，这里只写注释不执行）\n";
    return 0;
}