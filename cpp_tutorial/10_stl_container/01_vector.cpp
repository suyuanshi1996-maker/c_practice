// ============================================================
// 01_vector.cpp —— vector（会自动变长的数组）：容量、失效、删除和二维用法
// ============================================================
#include <iostream>   // 输入输出工具箱
#include <vector>     // 动态数组 vector 在这里
#include <algorithm>  // 算法工具箱，后面 remove_if 要用

int main()
{
    // ---------- 1. size 和 capacity 的区别 ----------
    // size 是「现在装了几个数」，capacity 是「已经申请好的空间能装几个数」
    std::vector<int> v;   // 创建一个空的整数动态数组
    std::cout << "初始: size=" << v.size() << " capacity=" << v.capacity() << "\n";

    for (int i = 0; i < 10; ++i) {   // 循环 10 次，把 0~9 依次塞进数组
        v.push_back(i);   // push_back：在数组末尾追加一个数
        std::cout << "  push " << i << " → size=" << v.size()
                  << " capacity=" << v.capacity() << "\n";   // 观察两个数字怎么变
    }

    // reserve 只把空间变大，数组里的元素个数不变；resize 会真的增减元素并用给定值填空位
    v.reserve(100);   // 提前申请好能装 100 个数的空间，避免以后反复扩容
    std::cout << "\nreserve(100) 后: size=" << v.size() << " capacity=" << v.capacity() << "\n";
    v.resize(12, -1);   // 把元素个数改成 12，原来 10 个，新多出来的 2 个都填 -1
    std::cout << "resize(12,-1) 后: size=" << v.size() << "\n";

    // ---------- 2. 越界访问：[] 不检查，at() 会检查 ----------
    try {   // try 里放可能出错的代码，一出错就跳到 catch 处理
        std::cout << "\nat(999) 会抛异常: ";
        std::cout << v.at(999) << "\n";   // at() 发现下标超范围，直接抛异常
    } catch (const std::out_of_range& e) {   // 接住「下标越界」这种异常
        std::cout << "捕获 out_of_range: " << e.what() << "\n";   // e.what() 是错误说明
    }
    // v[999] 是 UB（未定义行为，结果谁也说不准），可能悄悄读到一块垃圾数据

    // ---------- 3. 迭代器失效：扩容后旧指针全废 ----------
    std::vector<int> w{1, 2, 3};
    int* first = &w[0];   // 记下第一个元素在内存里的地址
    w.push_back(4);   // 空间不够时 vector 会换一块更大的内存，把数据整体搬过去
    // 打印前后地址对比：地址变了就说明数据搬家了，旧指针/迭代器都不能再用
    std::cout << "\n扩容前首元素地址 " << static_cast<void*>(first)
              << "\n扩容后首元素地址 " << static_cast<void*>(&w[0])
              << "\n（地址变了说明内存搬了，旧指针/迭代器已失效）\n";

    // 正确做法：提前 reserve 好足够的空间，或者别长期保存元素地址
    w.reserve(100);   // 提前要够空间，后面再追加就不会搬家
    int* stable = &w[0];   // 重新记下首元素地址
    w.push_back(5);   // 这时候还有空间，不会重新分配内存
    std::cout << "reserve 之后追加，首元素地址不变? "
              << (stable == &w[0]) << "\n";   // 输出 1 表示地址没变

    // ---------- 4. 删除元素的正确写法 ----------
    std::vector<int> nums{1, 2, 3, 4, 5, 6, 7, 8};
    std::cout << "\n原始: ";
    for (int x : nums) std::cout << x << " ";   // 范围 for：挨个把数组里的数拿出来看

    // erase 会返回「被删元素后面那个位置」的迭代器，所以这样写不会用到失效的位置
    for (auto it = nums.begin(); it != nums.end(); ) {   // ++it 放在循环体里，别写在括号里
        if (*it % 2 == 0) it = nums.erase(it);   // 是偶数就删掉，并把 it 接到下一个位置
        else ++it;   // 不是偶数就正常往后走一步
    }
    std::cout << "\n删掉偶数后: ";
    for (int x : nums) std::cout << x << " ";
    std::cout << "\n";

    // 更简洁的常用套路：erase-remove 惯用法
    std::vector<int> n2{1, 2, 3, 4, 5, 6};
    // remove_if 把要留下的数挪到前面，返回新的「末尾」；再用 erase 把后面那段删掉
    n2.erase(std::remove_if(n2.begin(), n2.end(), [](int x) { return x > 3; }), n2.end());
    std::cout << "erase-remove 删掉 >3 后: ";
    for (int x : n2) std::cout << x << " ";
    std::cout << "\n";

    // C++20 提供了 std::erase_if，一行就能删干净
    std::vector<int> n3{1, 2, 3, 4};
    std::erase_if(n3, [](int x) { return x < 3; });   // 把所有小于 3 的数删掉
    std::cout << "C++20 erase_if 删掉 <3 后: ";
    for (int x : n3) std::cout << x << " ";
    std::cout << "\n";

    // ---------- 5. 二维数组：vector<vector<int>> 每行单独申请内存，不是一整块 ----------
    // 造一个 3 行 4 列的二维数组，先全部填 0
    std::vector<std::vector<int>> matrix(3, std::vector<int>(4, 0));
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 4; ++j)
            matrix[i][j] = i * 4 + j;   // 给每一格填上编号：0,1,2,...

    std::cout << "\n3x4 矩阵:\n";
    for (const auto& row : matrix) {   // 一行一行拿出来
        for (int x : row) std::cout << x << "\t";   // \t 是制表符，用来对齐
        std::cout << "\n";
    }

    // 要求高性能时用一维数组模拟二维：内存是一整块连续的，读取速度更快
    constexpr int R = 3, C = 4;
    std::vector<int> flat(R * C);   // 一共 3*4=12 个位置
    // 用一个小工具把「第 i 行第 j 列」换算成一维下标：i * 列数 + j
    auto at = [&](int i, int j) -> int& { return flat[i * C + j]; };
    at(1, 2) = 99;   // 相当于二维数组的 flat[1][2] = 99
    std::cout << "一维模拟二维 flat[1*4+2] = " << flat[1 * 4 + 2] << "\n";
    return 0;
}
