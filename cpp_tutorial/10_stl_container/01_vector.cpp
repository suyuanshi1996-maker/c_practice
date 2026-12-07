// ============================================================
// 01_vector.cpp —— vector 的容量、迭代器失效、正确删除、二维用法
// ============================================================
#include <iostream>
#include <vector>
#include <algorithm>

int main()
{
    // ---------- 1. size vs capacity ----------
    std::vector<int> v;
    std::cout << "初始: size=" << v.size() << " capacity=" << v.capacity() << "\n";

    for (int i = 0; i < 10; ++i) {
        v.push_back(i);
        std::cout << "  push " << i << " → size=" << v.size()
                  << " capacity=" << v.capacity() << "\n";
    }

    // reserve 只改容量，不改大小；resize 改大小并填充
    v.reserve(100);
    std::cout << "\nreserve(100) 后: size=" << v.size() << " capacity=" << v.capacity() << "\n";
    v.resize(12, -1);
    std::cout << "resize(12,-1) 后: size=" << v.size() << "\n";

    // ---------- 2. 越界：operator[] 不检查，at() 检查 ----------
    try {
        std::cout << "\nat(999) 会抛异常: ";
        std::cout << v.at(999) << "\n";
    } catch (const std::out_of_range& e) {
        std::cout << "捕获 out_of_range: " << e.what() << "\n";
    }
    // v[999] 是 UB，可能静默读到垃圾值

    // ---------- 3. 迭代器失效：扩容后旧指针全废 ----------
    std::vector<int> w{1, 2, 3};
    int* first = &w[0];
    w.push_back(4);            // 可能触发扩容，重新分配
    std::cout << "\n扩容前首元素地址 " << static_cast<void*>(first)
              << "\n扩容后首元素地址 " << static_cast<void*>(&w[0])
              << "\n（地址变了说明内存搬了，旧指针/迭代器已失效）\n";

    // 正确做法：预留足够容量，或不要长期持有元素地址
    w.reserve(100);
    int* stable = &w[0];
    w.push_back(5);
    std::cout << "reserve 之后追加，首元素地址不变? "
              << (stable == &w[0]) << "\n";

    // ---------- 4. 删除元素的正确写法 ----------
    std::vector<int> nums{1, 2, 3, 4, 5, 6, 7, 8};
    std::cout << "\n原始: ";
    for (int x : nums) std::cout << x << " ";

    // erase 返回下一个有效迭代器，所以这样写不会失效
    for (auto it = nums.begin(); it != nums.end(); ) {
        if (*it % 2 == 0) it = nums.erase(it);
        else ++it;
    }
    std::cout << "\n删掉偶数后: ";
    for (int x : nums) std::cout << x << " ";
    std::cout << "\n";

    // 更简洁：erase-remove 惯用法
    std::vector<int> n2{1, 2, 3, 4, 5, 6};
    n2.erase(std::remove_if(n2.begin(), n2.end(), [](int x) { return x > 3; }), n2.end());
    std::cout << "erase-remove 删掉 >3 后: ";
    for (int x : n2) std::cout << x << " ";
    std::cout << "\n";

    // C++20 的 std::erase_if 一行搞定
    std::vector<int> n3{1, 2, 3, 4};
    std::erase_if(n3, [](int x) { return x < 3; });
    std::cout << "C++20 erase_if 删掉 <3 后: ";
    for (int x : n3) std::cout << x << " ";
    std::cout << "\n";

    // ---------- 5. 二维：vector<vector<T>> 每行独立分配，缓存不友好 ----------
    std::vector<std::vector<int>> matrix(3, std::vector<int>(4, 0));
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 4; ++j)
            matrix[i][j] = i * 4 + j;

    std::cout << "\n3x4 矩阵:\n";
    for (const auto& row : matrix) {
        for (int x : row) std::cout << x << "\t";
        std::cout << "\n";
    }

    // 高性能场景用一维数组模拟二维：连续内存，缓存友好
    constexpr int R = 3, C = 4;
    std::vector<int> flat(R * C);
    auto at = [&](int i, int j) -> int& { return flat[i * C + j]; };
    at(1, 2) = 99;
    std::cout << "一维模拟二维 flat[1*4+2] = " << flat[1 * 4 + 2] << "\n";
    return 0;
}