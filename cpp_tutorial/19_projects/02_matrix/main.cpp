// ============================================================
// main.cpp —— 矩阵库的功能演示 + 各种错误场景
// 构建：cmake -S . -B build && cmake --build build -j && ./build/matrix_demo
// ============================================================
#include "matrix.h"

#include <chrono>      // 计时工具，用来测耗时
#include <cmath>       // 数学函数
#include <iostream>    // 屏幕输入输出
#include <stdexcept>   // 标准异常类型

int main()
{
    using mathx::Matrix;   // 引入 Matrix，后面不用写 mathx:: 前缀

    // ---------- 1. 初始化列表构造 ----------
    std::cout << "=== 构造 ===\n";
    Matrix a{{1, 2, 3},   // 2 行 3 列的矩阵 A
             {4, 5, 6}};
    std::cout << "A (" << a.rows() << "x" << a.cols() << "):\n" << a;

    Matrix b{{7, 8},      // 3 行 2 列的矩阵 B
             {9, 10},
             {11, 12}};
    std::cout << "B (" << b.rows() << "x" << b.cols() << "):\n" << b;

    // ---------- 2. 转置（行变列、列变行） ----------
    std::cout << "=== A 的转置 ===\n" << a.transpose();

    // ---------- 3. 矩阵乘 ----------
    std::cout << "=== A * B（2x3 * 3x2 = 2x2）===\n" << a * b;

    // ---------- 4. 标量乘、加减 ----------
    std::cout << "=== A * 2 ===\n" << a * 2.0;   // 每个元素都乘 2

    Matrix i2 = Matrix::identity(2);   // 2×2 单位矩阵：相当于乘法里的「1」，乘它结果不变
    std::cout << "=== 2x2 单位矩阵 ===\n" << i2;
    std::cout << "=== B(3x2) * I2 应等于 B，验证: "
              << (b * i2).almost_equal(b) << " ===\n";   // 1 表示相等，0 表示不相等

    // ---------- 5. 随机矩阵 + 转置两次复原 ----------
    std::cout << "=== 随机矩阵 ===\n";
    Matrix r = Matrix::random(2, 3, 2026);   // 2×3 随机矩阵，种子 2026 保证每次结果一样
    std::cout << r;
    std::cout << "  转置两次是否等于原矩阵: " << r.transpose().transpose().almost_equal(r) << "\n";

    // ---------- 6. 错误处理：维度不匹配 ----------
    std::cout << "\n=== 维度不匹配要抛异常，不能算错 ===\n";
    try {
        Matrix bad = a + b;              // 2x3 + 3x2，尺寸不同，会抛异常
        (void)bad;                       // 告诉编译器「这个变量我知道没用」（避免警告）
    } catch (const std::invalid_argument& e) {   // 接住异常，打印原因
        std::cout << "  A + B 被拒绝: " << e.what() << "\n";
    }

    try {
        Matrix bad = b * b;              // 3x2 * 3x2，左列 2 != 右行 3
        (void)bad;
    } catch (const std::invalid_argument& e) {
        std::cout << "  B * B 被拒绝: " << e.what() << "\n";
    }

    // ---------- 7. 越界访问 ----------
    std::cout << "\n=== 越界访问 ===\n";
    try {
        double v = a(5, 5);              // A 只有 2 行 3 列，访问 (5,5) 越界
        (void)v;
    } catch (const std::out_of_range& e) {   // 越界抛 out_of_range
        std::cout << "  a(5,5): " << e.what() << "\n";
    }

    // ---------- 8. 性能小测：100x100 乘法 ----------
    std::cout << "\n=== 100x100 乘法耗时 ===\n";
    Matrix m1 = Matrix::random(100, 100, 1);
    Matrix m2 = Matrix::random(100, 100, 2);
    auto t0 = std::chrono::steady_clock::now();   // 记录开始时间
    Matrix m3 = m1 * m2;
    auto t1 = std::chrono::steady_clock::now();   // 记录结束时间
    // 时间差换算成毫秒
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
    std::cout << "  100x100 矩阵乘耗时 " << ms << " ms，结果 0,0 位置 = " << m3(0, 0) << "\n";
    std::cout << "  复杂度 O(n^3) = 100 万次乘加，这个量级应该是毫秒以下\n";

    // 如果还想让矩阵乘更快，可以从这些方向继续优化：
    std::cout << "\n=== 继续往下走的优化方向 ===\n"
              << "  1) 分块（blocking）提高缓存命中\n"
              << "  2) 循环顺序按行主序调整（i-k-j 已经比 i-j-k 快很多）\n"
              << "  3) SIMD / OpenMP 并行\n"
              << "  4) 真正生产环境直接用 Eigen / BLAS，别自己写\n";
    return 0;
}
