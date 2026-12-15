// ============================================================
// 03_new_delete.cpp —— 动态内存：new/delete 的四条铁律和更省心的替代写法
// ============================================================
#include <iostream>
#include <memory>   // 智能指针
#include <vector>
#include <new>      // std::bad_alloc、std::nothrow

struct Point {
    int x, y;
    // 构造函数：创建对象时自动执行（这里打印一行方便观察）
    Point(int a, int b) : x(a), y(b) { std::cout << "  Point(" << x << "," << y << ") 构造\n"; }
    // 析构函数：对象销毁时自动执行
    ~Point() { std::cout << "  Point(" << x << "," << y << ") 析构\n"; }
};

int main()
{
    // ---------- 1. 用 new 创建一个对象 ----------
    std::cout << "=== new 单个对象 ===\n";
    Point* p = new Point(1, 2);   // 在堆上申请内存并构造对象，返回它的地址
    std::cout << "p->x = " << p->x << "\n";   // 指针用 -> 访问对象的成员
    delete p;                  // 用完了必须还回去，new 和 delete 要配对
    p = nullptr;               // 好习惯：还完把指针置空，防止后面误用

    // ---------- 2. 数组：new[] 必须配 delete[] ----------
    std::cout << "\n=== new[] 数组 ===\n";
    int* arr = new int[5]{1, 2, 3, 4, 5};   // 申请 5 个 int 的数组并初始化
    std::cout << "arr[2] = " << arr[2] << "\n";
    delete[] arr;              // 方括号不能漏！漏了是未定义行为
    arr = nullptr;

    // ---------- 3. 内存泄漏：new 了却忘了 delete，那块内存直到程序结束才归还 ----------
    std::cout << "\n=== 泄漏演示（故意不 delete，进程结束才回收）===\n";
    Point* leak = new Point(3, 4);
    (void)leak;                // 假装用了这个变量，让编译器别报警告

    // ---------- 4. new 失败会抛异常，而不是返回空指针 ----------
    std::cout << "\n=== 分配失败的处理 ===\n";
    try {   // try 包住的代码如果出异常，会被下面的 catch 接住
        // 申请一个天文数字（1 左移 46 位，约 64TB），肯定不够，通常会直接抛 bad_alloc
        std::vector<char> huge(static_cast<size_t>(1) << 46);
    } catch (const std::bad_alloc& e) {   // 接住「内存不够」这个异常
        std::cout << "  捕获 bad_alloc: " << e.what() << "\n";
    }

    // nothrow 版本：失败了返回 nullptr，不会抛异常
    int* q = new (std::nothrow) int[10];
    std::cout << "nothrow 分配成功? " << (q != nullptr) << "\n";
    delete[] q;

    // ---------- 5. 现代写法：用智能指针和容器，一行 delete 都不用写 ----------
    std::cout << "\n=== 现代写法 ===\n";
    {
        auto up = std::make_unique<Point>(5, 6);     // 智能指针：离开这个花括号自动 delete
        std::cout << "unique_ptr 里的点: (" << up->x << "," << up->y << ")\n";
    }   // 走到这里，up 自动析构，里面的 Point 被自动 delete

    {
        std::vector<Point> pts;
        pts.emplace_back(7, 8);      // 直接在容器的内存里构造对象，省掉一次临时对象拷贝
        std::cout << "vector 里的点: (" << pts[0].x << "," << pts[0].y << ")\n";
    }   // vector 析构时自动释放里面所有元素

    std::cout << "\n=== 铁律总结 ===\n"
              << "1) new 配 delete，new[] 配 delete[]\n"
              << "2) delete 后立即置 nullptr\n"
              << "3) 不要 delete 栈上的地址、不要重复 delete\n"
              << "4) 现代 C++ 里几乎不该出现裸 new/delete\n";
    return 0;
}
