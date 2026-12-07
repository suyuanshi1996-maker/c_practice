// ============================================================
// matrix.h —— 矩阵库接口
// 构建：cmake -S . -B build && cmake --build build -j && ./build/matrix_demo
// ============================================================
#pragma once

#include <initializer_list>
#include <cstddef>
#include <iosfwd>
#include <vector>

namespace mathx {

class Matrix {
public:
    // 构造：rows × cols，元素初始化为 0
    Matrix(std::size_t rows, std::size_t cols);

    // 从二维初始化列表构造：Matrix m{{1,2},{3,4}};
    Matrix(std::initializer_list<std::initializer_list<double>> init);

    static Matrix identity(std::size_t n);          // 单位矩阵
    static Matrix random(std::size_t rows, std::size_t cols, unsigned seed = 42);

    std::size_t rows() const { return rows_; }
    std::size_t cols() const { return cols_; }

    // 二维访问：m(1, 2) = 5.0
    double& operator()(std::size_t r, std::size_t c);
    double  operator()(std::size_t r, std::size_t c) const;

    // 算术
    Matrix operator+(const Matrix& o) const;
    Matrix operator-(const Matrix& o) const;
    Matrix operator*(const Matrix& o) const;        // 矩阵乘
    Matrix operator*(double scalar) const;          // 标量乘
    Matrix transpose() const;

    // 比较（浮点用容差）
    bool almost_equal(const Matrix& o, double eps = 1e-9) const;

    // 打印：std::cout << m;
    friend std::ostream& operator<<(std::ostream& os, const Matrix& m);

private:
    std::size_t rows_, cols_;
    std::vector<double> data_;                      // 行主序，连续内存

    void check_same_shape(const Matrix& o, const char* op) const;
};

}  // namespace mathx