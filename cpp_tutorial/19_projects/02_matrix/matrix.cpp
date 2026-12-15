// ============================================================
// matrix.cpp —— 矩阵库的具体实现（按行一条条存所有元素，内存连续）
// ============================================================
#include "matrix.h"

#include <cmath>       // std::abs 取绝对值
#include <iomanip>     // std::setw / setprecision 控制输出格式
#include <ostream>     // std::ostream 输出流
#include <random>      // 随机数生成器
#include <stdexcept>   // 标准异常类型
#include <string>      // 字符串

namespace mathx {

Matrix::Matrix(std::size_t rows, std::size_t cols)
    : rows_(rows), cols_(cols), data_(rows * cols, 0.0)   // 先按 rows*cols 个元素全部填 0
{
    // 行数或列数不能是 0，否则没法构成矩阵
    if (rows == 0 || cols == 0) throw std::invalid_argument("矩阵维度必须大于 0");
}

Matrix::Matrix(std::initializer_list<std::initializer_list<double>> init)
    : rows_(init.size()), cols_(0)
{
    if (rows_ == 0) throw std::invalid_argument("不能构造空矩阵");
    cols_ = init.begin()->size();                   // 以第一行的列数为准
    if (cols_ == 0) throw std::invalid_argument("列数不能为 0");

    data_.reserve(rows_ * cols_);                   // 预留好空间，后面添加不用反复扩容
    for (const auto& row : init) {                  // 一行一行处理
        if (row.size() != cols_)
            throw std::invalid_argument("每行列数必须一致");   // 每行长度必须一样，否则不成矩阵
        for (double v : row) data_.push_back(v);    // 把这一行的数依次存进去
    }
}

Matrix Matrix::identity(std::size_t n)
{
    Matrix m(n, n);   // 先造一个 n×n 的全 0 矩阵
    for (std::size_t i = 0; i < n; ++i) m(i, i) = 1.0;   // 对角线（第 i 行第 i 列）改成 1
    return m;
}

Matrix Matrix::random(std::size_t rows, std::size_t cols, unsigned seed)
{
    Matrix m(rows, cols);
    std::mt19937 gen(seed);                            // 随机数引擎，seed 相同则结果相同
    std::uniform_int_distribution<int> dist(-9, 9);    // 等概率生成 -9 到 9 之间的整数
    for (std::size_t r = 0; r < rows; ++r)
        for (std::size_t c = 0; c < cols; ++c)
            m(r, c) = static_cast<double>(dist(gen));   // 转成小数存进矩阵
    return m;
}

// ---------- 元素访问：越界直接抛异常，不玩 UB ----------
// UB（未定义行为）= 标准不保证结果，可能崩溃也可能悄悄读错数据；这里主动检查并报错更安全
double& Matrix::operator()(std::size_t r, std::size_t c)
{
    if (r >= rows_ || c >= cols_)
        throw std::out_of_range("下标越界: (" + std::to_string(r) + "," + std::to_string(c) + ")");
    return data_[r * cols_ + c];   // 把二维坐标 (r,c) 换算成一维下标：第 r 行要跳过 r 个整行
}

double Matrix::operator()(std::size_t r, std::size_t c) const
{
    if (r >= rows_ || c >= cols_)
        throw std::out_of_range("下标越界: (" + std::to_string(r) + "," + std::to_string(c) + ")");
    return data_[r * cols_ + c];
}

void Matrix::check_same_shape(const Matrix& o, const char* op) const
{
    // 尺寸不同就抛异常，并把两个矩阵的尺寸都写进报错信息里
    if (rows_ != o.rows_ || cols_ != o.cols_)
        throw std::invalid_argument(std::string(op) + " 要求维度相同: ("
            + std::to_string(rows_) + "x" + std::to_string(cols_) + ") vs ("
            + std::to_string(o.rows_) + "x" + std::to_string(o.cols_) + ")");
}

Matrix Matrix::operator+(const Matrix& o) const
{
    check_same_shape(o, "+");   // 尺寸不同会抛异常
    Matrix r(rows_, cols_);     // 结果矩阵，先全部填 0
    // 两个矩阵每个对应位置的元素相加
    for (std::size_t i = 0; i < data_.size(); ++i) r.data_[i] = data_[i] + o.data_[i];
    return r;
}

Matrix Matrix::operator-(const Matrix& o) const
{
    check_same_shape(o, "-");   // 尺寸不同会抛异常
    Matrix r(rows_, cols_);     // 结果矩阵，先全部填 0
    // 两个矩阵每个对应位置的元素相减
    for (std::size_t i = 0; i < data_.size(); ++i) r.data_[i] = data_[i] - o.data_[i];
    return r;
}

Matrix Matrix::operator*(const Matrix& o) const
{
    if (cols_ != o.rows_)   // 左矩阵的列数必须等于右矩阵的行数，才能相乘
        throw std::invalid_argument("矩阵乘要求左列数 == 右行数: ("
            + std::to_string(rows_) + "x" + std::to_string(cols_) + ") * ("
            + std::to_string(o.rows_) + "x" + std::to_string(o.cols_) + ")");

    Matrix r(rows_, o.cols_);                       // 结果矩阵：rows_ 行 o.cols_ 列，已全零
    // 按 i-k-j 的顺序循环，对缓存更友好：i 是结果的行，k 是中间累加的列，j 是结果的列
    for (std::size_t i = 0; i < rows_; ++i)
        for (std::size_t k = 0; k < cols_; ++k) {
            const double aik = data_[i * cols_ + k];
            if (aik == 0.0) continue;               // 跳过 0，稀疏矩阵常见优化（省掉乘 0 的活）
            for (std::size_t j = 0; j < o.cols_; ++j)
                r.data_[i * o.cols_ + j] += aik * o.data_[k * o.cols_ + j];   // 累加到结果里
        }
    return r;
}

Matrix Matrix::operator*(double scalar) const
{
    Matrix r(rows_, cols_);
    // 每个元素都乘以这个数
    for (std::size_t i = 0; i < data_.size(); ++i) r.data_[i] = data_[i] * scalar;
    return r;
}

Matrix Matrix::transpose() const
{
    Matrix r(cols_, rows_);   // 转置后行列数互换
    // 原来的第 i 行第 j 列，搬到新矩阵的第 j 行第 i 列
    for (std::size_t i = 0; i < rows_; ++i)
        for (std::size_t j = 0; j < cols_; ++j)
            r.data_[j * rows_ + i] = data_[i * cols_ + j];
    return r;
}

bool Matrix::almost_equal(const Matrix& o, double eps) const
{
    if (rows_ != o.rows_ || cols_ != o.cols_) return false;   // 尺寸都不一样直接不相等
    for (std::size_t i = 0; i < data_.size(); ++i)
        if (std::abs(data_[i] - o.data_[i]) > eps) return false;   // 只要有一处差太多就不相等
    return true;
}

std::ostream& operator<<(std::ostream& os, const Matrix& m)
{
    for (std::size_t i = 0; i < m.rows_; ++i) {
        os << "  [";
        for (std::size_t j = 0; j < m.cols_; ++j) {
            // 每个数占 6 个字符宽、保留 1 位小数，看起来整齐
            os << std::setw(6) << std::fixed << std::setprecision(1) << m.data_[i * m.cols_ + j];
        }
        os << " ]\n";
    }
    return os;
}

}  // namespace mathx
