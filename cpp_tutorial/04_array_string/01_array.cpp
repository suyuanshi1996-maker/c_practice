// ============================================================
// 01_array.cpp —— 三种数组对比：原生数组 vs std::array vs std::vector
// ============================================================
#include <iostream>
#include <array>      // std::array：长度固定的数组
#include <vector>     // std::vector：长度能变的动态数组
#include <algorithm>  // std::sort 排序
#include <numeric>    // std::accumulate 求和

int main()
{
    // ---------- 1. 原生数组：长度必须在编译时就定死 ----------
    int raw[5] = {5, 3, 9, 1, 7};   // 5 个格子，放 5 个整数
    // sizeof(整个数组) 除以 sizeof(一个元素) = 元素个数
    std::cout << "原生数组 sizeof = " << sizeof(raw) << " 字节，元素数 "
              << sizeof(raw) / sizeof(raw[0]) << "\n";

    // 数组名在大多数场合会自动变成「指向第一个元素的指针」
    int* p = raw;   // 所以可以拿一个指针直接指向数组开头
    std::cout << "p[0]=" << p[0] << "  *(p+2)=" << *(p + 2) << "\n";   // 取第 1 个和第 3 个元素

    // ---------- 2. 原生数组不能赋值、不能比较、越界不报错 ----------
    int other[5];
    // other = raw;        // ❌ 编译错误：整个数组不能直接赋值
    // if (raw == other)   // ❌ 比较的是两个指针地址，永远为假
    // raw[10] = 1;        // ❌ 越界访问，属于未定义行为，可能悄悄改坏别的变量

    // ---------- 3. std::array：长度固定，但像普通对象一样好用 ----------
    std::array<int, 5> arr{5, 3, 9, 1, 7};   // 和原生数组一样是定长，但更安全
    std::cout << "\nstd::array size() = " << arr.size() << "\n";
    arr[0] = 50;                        // 可以修改里面的元素
    std::array<int, 5> copy = arr;      // ✅ 能整个复制一份（逐个元素拷贝）
    std::sort(copy.begin(), copy.end());   // 从小到大排序
    std::cout << "排序后: ";
    for (int v : copy) std::cout << v << " ";   // 挨个取出元素打印，这种写法叫范围 for
    std::cout << "\n";

    // ---------- 4. std::vector：大小运行时决定，空间不够会自动扩大 ----------
    std::vector<int> vec{1, 2, 3};
    vec.push_back(4);                   // 在末尾追加一个 4
    // 在开头插入 0；后面的元素都要往后挪，元素多时会很慢
    vec.insert(vec.begin(), 0);
    std::cout << "\nvector: ";
    for (int v : vec) std::cout << v << " ";
    // 容量是「当前最多能装多少」，大小是「实际装了多少」
    std::cout << "  容量=" << vec.capacity() << " 大小=" << vec.size() << "\n";

    // reserve 提前把空间备好，之后追加就不用反复搬家扩容了
    std::vector<int> big;
    big.reserve(100);   // 一次性预留 100 个元素的位置
    for (int i = 0; i < 100; ++i) big.push_back(i);
    std::cout << "reserve(100) 后容量 = " << big.capacity() << "\n";

    // ---------- 5. 求和：用 accumulate 比手写循环更不容易写错 ----------
    std::cout << "\nraw 求和 = " << std::accumulate(std::begin(raw), std::end(raw), 0) << "\n";

    // ---------- 6. 二维数组：内存里是一整块连续存放，按行访问更快 ----------
    constexpr int R = 3, C = 4;   // 3 行 4 列，constexpr 表示编译时就知道的常量
    int grid[R][C] = {};          // 全部初始化为 0
    for (int i = 0; i < R; ++i)
        for (int j = 0; j < C; ++j)
            grid[i][j] = i * C + j;   // 依次填入 0,1,2,... 方便观察布局

    std::cout << "\n二维数组（连续存放，行优先）:\n";
    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) std::cout << grid[i][j] << "\t";   // \t 是制表符，用来对齐
        std::cout << "\n";
    }
    // 用字节数算出首尾元素隔了多远，证明整个数组是连续存放的
    std::cout << "&grid[0][0] 到 &grid[2][3] 相差 "
              << (reinterpret_cast<char*>(&grid[2][3]) - reinterpret_cast<char*>(&grid[0][0]))
              << " 字节 = " << sizeof(grid) << "\n";
    return 0;
}
