// ============================================================
// main.cpp —— 矩阵库的功能演示 + 错误场景
// ============================================================
#include "matrix.h"

#include <chrono>
#include <cmath>
#include <iostream>
#include <stdexcept>

int main()
{
    using mathx::Matrix;

    // ---------- 1. 初始化列表构造 ----------
    std::cout << "=== 构造 ===\n";
    Matrix a{{1, 2, 3},
             {4, 5, 6}};
    std::cout << "A (" << a.rows() << "x" << a.cols() << "):\n" << a;

    Matrix b{{7, 8},
             {9, 10},
             {11, 12}};
    std::cout << "B (" << b.rows() << "x" << b.cols() << "):\n" << b;

    // ---------- 2. 转置 ----------
    std::cout << "=== A 的转置 ===\n" << a.transpose();

    // ---------- 3. 矩阵乘 ----------
    std::cout << "=== A * B（2x3 * 3x2 = 2x2）===\n" << a * b;

    // ---------- 4. 标量乘、加减 ----------
    std::cout << "=== A * 2 ===\n" << a * 2.0;

    Matrix i2 = Matrix::identity(2);
    std::cout << "=== 2x2 单位矩阵 ===\n" << i2;
    std::cout << "=== B(3x2) * I2 应等于 B，验证: "
              << (b * i2).almost_equal(b) << " ===\n";

    // ---------- 5. 随机矩阵 + 转置两次复原 ----------
    std::cout << "=== 随机矩阵 ===\n";
    Matrix r = Matrix::random(2, 3, 2026);
    std::cout << r;
    std::cout << "  转置两次是否等于原矩阵: " << r.transpose().transpose().almost_equal(r) << "\n";

    // ---------- 6. 错误处理：维度不匹配 ----------
    std::cout << "\n=== 维度不匹配要抛异常，不能算错 ===\n";
    try {
        Matrix bad = a + b;              // 2x3 + 3x2
        (void)bad;
    } catch (const std::invalid_argument& e) {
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
        double v = a(5, 5);
        (void)v;
    } catch (const std::out_of_range& e) {
        std::cout << "  a(5,5): " << e.what() << "\n";
    }

    // ---------- 8. 性能小测：100x100 乘法 ----------
    std::cout << "\n=== 100x100 乘法耗时 ===\n";
    Matrix m1 = Matrix::random(100, 100, 1);
    Matrix m2 = Matrix::random(100, 100, 2);
    auto t0 = std::chrono::steady_clock::now();
    Matrix m3 = m1 * m2;
    auto t1 = std::chrono::steady_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
    std::cout << "  100x100 矩阵乘耗时 " << ms << " ms，结果 0,0 位置 = " << m3(0, 0) << "\n";
    std::cout << "  复杂度 O(n^3) = 100 万次乘加，这个量级应该是毫秒以下\n";

    std::cout << "\n=== 继续往下走的优化方向 ===\n"
              << "  1) 分块（blocking）提高缓存命中\n"
              << "  2) 循环顺序按行主序调整（i-k-j 已经比 i-j-k 快很多）\n"
              << "  3) SIMD / OpenMP 并行\n"
              << "  4) 真正生产环境直接用 Eigen / BLAS，别自己写\n";
    return 0;
}