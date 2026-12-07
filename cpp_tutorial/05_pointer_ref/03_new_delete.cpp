// ============================================================
// 03_new_delete.cpp —— 动态内存：new/delete 的四条铁律与替代方案
// ============================================================
#include <iostream>
#include <memory>
#include <vector>
#include <new>

struct Point {
    int x, y;
    Point(int a, int b) : x(a), y(b) { std::cout << "  Point(" << x << "," << y << ") 构造\n"; }
    ~Point() { std::cout << "  Point(" << x << "," << y << ") 析构\n"; }
};

int main()
{
    // ---------- 1. 单个对象 ----------
    std::cout << "=== new 单个对象 ===\n";
    Point* p = new Point(1, 2);
    std::cout << "p->x = " << p->x << "\n";
    delete p;                  // 必须配对
    p = nullptr;               // 好习惯：置空，防止误用

    // ---------- 2. 数组：new[] 必须配 delete[] ----------
    std::cout << "\n=== new[] 数组 ===\n";
    int* arr = new int[5]{1, 2, 3, 4, 5};
    std::cout << "arr[2] = " << arr[2] << "\n";
    delete[] arr;              // 括号不能漏！漏了是 UB
    arr = nullptr;

    // ---------- 3. 内存泄漏：new 了但没 delete ----------
    std::cout << "\n=== 泄漏演示（故意不 delete，进程结束才回收）===\n";
    Point* leak = new Point(3, 4);
    (void)leak;                // 编译器别警告

    // ---------- 4. new 失败会抛异常，不返回 nullptr ----------
    std::cout << "\n=== 分配失败的处理 ===\n";
    try {
        // 申请一个天文数字，通常直接抛 bad_alloc
        std::vector<char> huge(static_cast<size_t>(1) << 46);
    } catch (const std::bad_alloc& e) {
        std::cout << "  捕获 bad_alloc: " << e.what() << "\n";
    }

    // nothrow 版本：失败返回 nullptr，不抛异常
    int* q = new (std::nothrow) int[10];
    std::cout << "nothrow 分配成功? " << (q != nullptr) << "\n";
    delete[] q;

    // ---------- 5. 现代写法：智能指针 + 容器，一行 delete 都不用写 ----------
    std::cout << "\n=== 现代写法 ===\n";
    {
        auto up = std::make_unique<Point>(5, 6);     // 离开作用域自动 delete
        std::cout << "unique_ptr 里的点: (" << up->x << "," << up->y << ")\n";
    }   // 这里自动析构

    {
        std::vector<Point> pts;
        pts.emplace_back(7, 8);      // 直接在容器里构造，避免临时对象
        std::cout << "vector 里的点: (" << pts[0].x << "," << pts[0].y << ")\n";
    }   // vector 析构时自动释放所有元素

    std::cout << "\n=== 铁律总结 ===\n"
              << "1) new 配 delete，new[] 配 delete[]\n"
              << "2) delete 后立即置 nullptr\n"
              << "3) 不要 delete 栈上的地址、不要重复 delete\n"
              << "4) 现代 C++ 里几乎不该出现裸 new/delete\n";
    return 0;
}