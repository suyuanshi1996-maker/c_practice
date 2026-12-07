// ============================================================
// matrix.cpp —— 矩阵库实现（行主序 + 连续内存）
// ============================================================
#include "matrix.h"

#include <cmath>
#include <iomanip>
#include <ostream>
#include <random>
#include <stdexcept>
#include <string>

namespace mathx {

Matrix::Matrix(std::size_t rows, std::size_t cols)
    : rows_(rows), cols_(cols), data_(rows * cols, 0.0)
{
    if (rows == 0 || cols == 0) throw std::invalid_argument("矩阵维度必须大于 0");
}

Matrix::Matrix(std::initializer_list<std::initializer_list<double>> init)
    : rows_(init.size()), cols_(0)
{
    if (rows_ == 0) throw std::invalid_argument("不能构造空矩阵");
    cols_ = init.begin()->size();                   // 以第一行的列数为准
    if (cols_ == 0) throw std::invalid_argument("列数不能为 0");

    data_.reserve(rows_ * cols_);
    for (const auto& row : init) {
        if (row.size() != cols_)
            throw std::invalid_argument("每行列数必须一致");
        for (double v : row) data_.push_back(v);
    }
}

Matrix Matrix::identity(std::size_t n)
{
    Matrix m(n, n);
    for (std::size_t i = 0; i < n; ++i) m(i, i) = 1.0;
    return m;
}

Matrix Matrix::random(std::size_t rows, std::size_t cols, unsigned seed)
{
    Matrix m(rows, cols);
    std::mt19937 gen(seed);
    std::uniform_int_distribution<int> dist(-9, 9);
    for (std::size_t r = 0; r < rows; ++r)
        for (std::size_t c = 0; c < cols; ++c)
            m(r, c) = static_cast<double>(dist(gen));
    return m;
}

// ---------- 元素访问：越界直接抛异常，不玩 UB ----------
double& Matrix::operator()(std::size_t r, std::size_t c)
{
    if (r >= rows_ || c >= cols_)
        throw std::out_of_range("下标越界: (" + std::to_string(r) + "," + std::to_string(c) + ")");
    return data_[r * cols_ + c];
}

double Matrix::operator()(std::size_t r, std::size_t c) const
{
    if (r >= rows_ || c >= cols_)
        throw std::out_of_range("下标越界: (" + std::to_string(r) + "," + std::to_string(c) + ")");
    return data_[r * cols_ + c];
}

void Matrix::check_same_shape(const Matrix& o, const char* op) const
{
    if (rows_ != o.rows_ || cols_ != o.cols_)
        throw std::invalid_argument(std::string(op) + " 要求维度相同: ("
            + std::to_string(rows_) + "x" + std::to_string(cols_) + ") vs ("
            + std::to_string(o.rows_) + "x" + std::to_string(o.cols_) + ")");
}

Matrix Matrix::operator+(const Matrix& o) const
{
    check_same_shape(o, "+");
    Matrix r(rows_, cols_);
    for (std::size_t i = 0; i < data_.size(); ++i) r.data_[i] = data_[i] + o.data_[i];
    return r;
}

Matrix Matrix::operator-(const Matrix& o) const
{
    check_same_shape(o, "-");
    Matrix r(rows_, cols_);
    for (std::size_t i = 0; i < data_.size(); ++i) r.data_[i] = data_[i] - o.data_[i];
    return r;
}

Matrix Matrix::operator*(const Matrix& o) const
{
    if (cols_ != o.rows_)
        throw std::invalid_argument("矩阵乘要求左列数 == 右行数: ("
            + std::to_string(rows_) + "x" + std::to_string(cols_) + ") * ("
            + std::to_string(o.rows_) + "x" + std::to_string(o.cols_) + ")");

    Matrix r(rows_, o.cols_);                       // 已全零
    for (std::size_t i = 0; i < rows_; ++i)
        for (std::size_t k = 0; k < cols_; ++k) {
            const double aik = data_[i * cols_ + k];
            if (aik == 0.0) continue;               // 跳过 0，稀疏矩阵常见优化
            for (std::size_t j = 0; j < o.cols_; ++j)
                r.data_[i * o.cols_ + j] += aik * o.data_[k * o.cols_ + j];
        }
    return r;
}

Matrix Matrix::operator*(double scalar) const
{
    Matrix r(rows_, cols_);
    for (std::size_t i = 0; i < data_.size(); ++i) r.data_[i] = data_[i] * scalar;
    return r;
}

Matrix Matrix::transpose() const
{
    Matrix r(cols_, rows_);
    for (std::size_t i = 0; i < rows_; ++i)
        for (std::size_t j = 0; j < cols_; ++j)
            r.data_[j * rows_ + i] = data_[i * cols_ + j];
    return r;
}

bool Matrix::almost_equal(const Matrix& o, double eps) const
{
    if (rows_ != o.rows_ || cols_ != o.cols_) return false;
    for (std::size_t i = 0; i < data_.size(); ++i)
        if (std::abs(data_[i] - o.data_[i]) > eps) return false;
    return true;
}

std::ostream& operator<<(std::ostream& os, const Matrix& m)
{
    for (std::size_t i = 0; i < m.rows_; ++i) {
        os << "  [";
        for (std::size_t j = 0; j < m.cols_; ++j) {
            os << std::setw(6) << std::fixed << std::setprecision(1) << m.data_[i * m.cols_ + j];
        }
        os << " ]\n";
    }
    return os;
}

}  // namespace mathx