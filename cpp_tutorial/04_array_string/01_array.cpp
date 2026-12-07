// ============================================================
// 01_array.cpp —— 原生数组 vs std::array vs std::vector
// ============================================================
#include <iostream>
#include <array>
#include <vector>
#include <algorithm>
#include <numeric>

int main()
{
    // ---------- 1. 原生数组：长度必须在编译期确定 ----------
    int raw[5] = {5, 3, 9, 1, 7};
    std::cout << "原生数组 sizeof = " << sizeof(raw) << " 字节，元素数 "
              << sizeof(raw) / sizeof(raw[0]) << "\n";

    // 数组名在大多数场合会"退化"成指向首元素的指针
    int* p = raw;
    std::cout << "p[0]=" << p[0] << "  *(p+2)=" << *(p + 2) << "\n";

    // ---------- 2. 原生数组不能赋值、不能比较、越界不报错 ----------
    int other[5];
    // other = raw;        // ❌ 编译错误
    // if (raw == other)   // ❌ 比较的是指针地址，永远为假
    // raw[10] = 1;        // ❌ 越界，UB，可能静默改坏别的变量

    // ---------- 3. std::array：定长但"像个对象" ----------
    std::array<int, 5> arr{5, 3, 9, 1, 7};
    std::cout << "\nstd::array size() = " << arr.size() << "\n";
    arr[0] = 50;                        // 可改
    std::array<int, 5> copy = arr;      // ✅ 能整体赋值（逐元素拷贝）
    std::sort(copy.begin(), copy.end());
    std::cout << "排序后: ";
    for (int v : copy) std::cout << v << " ";
    std::cout << "\n";

    // ---------- 4. std::vector：运行期定长、能自动扩容 ----------
    std::vector<int> vec{1, 2, 3};
    vec.push_back(4);                   // 追加
    vec.insert(vec.begin(), 0);         // 头部插入（O(n)，慎用）
    std::cout << "\nvector: ";
    for (int v : vec) std::cout << v << " ";
    std::cout << "  容量=" << vec.capacity() << " 大小=" << vec.size() << "\n";

    // 预先 reserve 能避免多次扩容拷贝
    std::vector<int> big;
    big.reserve(100);
    for (int i = 0; i < 100; ++i) big.push_back(i);
    std::cout << "reserve(100) 后容量 = " << big.capacity() << "\n";

    // ---------- 5. 求和：accumulate 比手写循环更不容易错 ----------
    std::cout << "\nraw 求和 = " << std::accumulate(std::begin(raw), std::end(raw), 0) << "\n";

    // ---------- 6. 二维数组：内存连续、按行访问更快 ----------
    constexpr int R = 3, C = 4;
    int grid[R][C] = {};
    for (int i = 0; i < R; ++i)
        for (int j = 0; j < C; ++j)
            grid[i][j] = i * C + j;

    std::cout << "\n二维数组（连续存放，行优先）:\n";
    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) std::cout << grid[i][j] << "\t";
        std::cout << "\n";
    }
    std::cout << "&grid[0][0] 到 &grid[2][3] 相差 "
              << (reinterpret_cast<char*>(&grid[2][3]) - reinterpret_cast<char*>(&grid[0][0]))
              << " 字节 = " << sizeof(grid) << "\n";
    return 0;
}