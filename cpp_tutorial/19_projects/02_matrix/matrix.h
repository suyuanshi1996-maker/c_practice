// ============================================================
// matrix.h —— 矩阵库的对外接口（只写声明，具体实现在 matrix.cpp）
// 构建：cmake -S . -B build && cmake --build build -j && ./build/matrix_demo
// ============================================================
#pragma once   // 防止同一个 .cpp 文件重复包含这个头文件

#include <initializer_list>   // 支持用 {1, 2} 这种花括号列表创建对象
#include <cstddef>            // std::size_t，表示大小/下标用的无符号整数类型
#include <iosfwd>             // 只声明 std::ostream，不引入整个输入输出库（编译更快）
#include <vector>             // 可变长数组，用来存矩阵元素

namespace mathx {

class Matrix {
public:
    // 构造：rows × cols 的矩阵，所有元素先初始化为 0
    Matrix(std::size_t rows, std::size_t cols);

    // 从二维花括号列表构造：Matrix m{{1,2},{3,4}};
    Matrix(std::initializer_list<std::initializer_list<double>> init);

    // n×n 单位矩阵（对角线是 1，其余是 0）
    static Matrix identity(std::size_t n);
    // 随机矩阵，元素在 -9 到 9 之间；seed 是随机种子（同样的种子结果一样，方便复现）
    static Matrix random(std::size_t rows, std::size_t cols, unsigned seed = 42);

    std::size_t rows() const { return rows_; }   // 行数
    std::size_t cols() const { return cols_; }   // 列数

    // 二维访问：m(1, 2) 表示第 1 行第 2 列的元素（下标从 0 开始），可以读也可以改
    double& operator()(std::size_t r, std::size_t c);
    double  operator()(std::size_t r, std::size_t c) const;   // const 版本：只读

    // 算术运算（运算符重载：让自定义类型也能用 + - * 这些符号）
    Matrix operator+(const Matrix& o) const;   // 矩阵加法
    Matrix operator-(const Matrix& o) const;   // 矩阵减法
    Matrix operator*(const Matrix& o) const;   // 矩阵乘法
    Matrix operator*(double scalar) const;     // 标量乘：每个元素都乘同一个数
    Matrix transpose() const;                  // 转置：行和列互换

    // 比较两个矩阵是否「差不多相等」（小数不能直接比，所以允许一点误差 eps）
    bool almost_equal(const Matrix& o, double eps = 1e-9) const;

    // 打印：支持 std::cout << m;
    friend std::ostream& operator<<(std::ostream& os, const Matrix& m);

private:
    std::size_t rows_, cols_;                       // 行数、列数
    std::vector<double> data_;                      // 所有元素按行挨个存（行主序，连续内存）

    void check_same_shape(const Matrix& o, const char* op) const;   // 检查两个矩阵尺寸是否一样
};

}  // namespace mathx
