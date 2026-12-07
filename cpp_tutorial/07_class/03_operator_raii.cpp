// ============================================================
// 03_operator_raii.cpp —— 运算符重载 + RAII 封装（文件/锁/计时器）
// ============================================================
#include <iostream>
#include <string>
#include <chrono>
#include <fstream>
#include <mutex>

// ============================================================
// 一、运算符重载：一个复数类
// ============================================================
class Complex {
public:
    Complex(double r = 0, double i = 0) : re_(r), im_(i) {}

    // 成员 +=
    Complex& operator+=(const Complex& o) { re_ += o.re_; im_ += o.im_; return *this; }

    // 下标（这里没意义，演示写法）
    double operator[](int idx) const { return idx == 0 ? re_ : im_; }

    double real() const { return re_; }
    double imag() const { return im_; }

private:
    double re_ = 0, im_ = 0;
};

// 对称运算符用非成员函数：这样 1.5 + c 也能工作（左边能隐式转换）
Complex operator+(const Complex& a, const Complex& b)
{
    return Complex(a.real() + b.real(), a.imag() + b.imag());
}

// 流输出必须是非成员（左侧是 std::ostream）
std::ostream& operator<<(std::ostream& os, const Complex& c)
{
    return os << c.real() << (c.imag() >= 0 ? "+" : "") << c.imag() << "i";
}

// ============================================================
// 二、RAII：三种最常见的资源封装
// ============================================================

// 1) 文件句柄：构造打开，析构关闭
class FileHandle {
public:
    explicit FileHandle(const std::string& path) : file_(path)
    {
        if (!file_) throw std::runtime_error("打不开文件: " + path);
        std::cout << "  [FileHandle] 已打开 " << path << "\n";
    }
    ~FileHandle() { std::cout << "  [FileHandle] 自动关闭\n"; }   // 析构不抛异常
    std::ostream& stream() { return file_; }
private:
    std::ofstream file_;
};

// 2) 锁守卫：构造加锁，析构解锁（std::lock_guard 就是这个思路）
class MutexGuard {
public:
    explicit MutexGuard(std::mutex& m) : m_(m) { m_.lock(); }
    ~MutexGuard() { m_.unlock(); }
    MutexGuard(const MutexGuard&) = delete;             // 禁止拷贝：锁不能复制
    MutexGuard& operator=(const MutexGuard&) = delete;
private:
    std::mutex& m_;
};

// 3) 计时器：析构时打印耗时
class Timer {
public:
    explicit Timer(std::string name) : name_(std::move(name)), start_(std::chrono::steady_clock::now()) {}
    ~Timer()
    {
        auto ms = std::chrono::duration_cast<std::chrono::microseconds>(
                      std::chrono::steady_clock::now() - start_).count();
        std::cout << "  [Timer] " << name_ << " 耗时 " << ms << " 微秒\n";
    }
private:
    std::string name_;
    std::chrono::steady_clock::time_point start_;
};

int main()
{
    std::cout << "=== 运算符重载 ===\n";
    Complex a(1, 2), b(3, -1);
    std::cout << "a = " << a << "  b = " << b << "\n";
    std::cout << "a+b = " << (a + b) << "\n";
    Complex c = a;
    c += b;
    std::cout << "c=a; c+=b → " << c << "\n";
    std::cout << "c[0]=" << c[0] << " c[1]=" << c[1] << "\n";

    std::cout << "\n=== RAII 文件句柄 ===\n";
    {
        FileHandle fh("/tmp/_raii_demo.txt");
        fh.stream() << "RAII 写文件，不用手动 close\n";
    }   // 大括号一出，文件自动关闭并刷盘

    std::cout << "\n=== RAII 锁守卫 ===\n";
    std::mutex mtx;
    {
        MutexGuard g(mtx);
        std::cout << "  拿到锁，临界区执行中\n";
    }   // 自动解锁
    std::cout << "  已解锁\n";

    std::cout << "\n=== RAII 计时器 ===\n";
    {
        Timer t("空转 10 万次");
        volatile long sum = 0;
        for (int i = 0; i < 100000; ++i) sum += i;
        (void)sum;
    }   // 析构时打印耗时

    std::cout << "\n核心思想：资源释放写在析构函数里，就不怕提前 return 或抛异常\n";
    return 0;
}