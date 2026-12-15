// ============================================================
// 03_operator_raii.cpp —— 运算符重载 + RAII（让对象替你管资源，用完自动释放）
// ============================================================
#include <iostream>   // 输入输出工具箱，std::cout 在这里
#include <string>     // 字符串工具箱
#include <chrono>     // 计时工具，std::chrono 在这里
#include <fstream>    // 文件读写工具，std::ofstream 在这里
#include <mutex>      // 互斥锁，std::mutex 在这里

// ============================================================
// 一、运算符重载：让自定义类型也能用 +、<< 这些符号
// ============================================================
// Complex：复数（有实部和虚部，比如 1+2i）
class Complex {
public:
    Complex(double r = 0, double i = 0) : re_(r), im_(i) {}   // 构造：实部 r、虚部 i，默认都是 0

    // 重载 +=：让 c += other 对复数也能用；返回自己是为了能连着写 a += b
    Complex& operator+=(const Complex& o) { re_ += o.re_; im_ += o.im_; return *this; }

    // 重载下标 []：这里只是演示写法，约定 0 返回实部、1 返回虚部
    double operator[](int idx) const { return idx == 0 ? re_ : im_; }

    double real() const { return re_; }   // 取实部
    double imag() const { return im_; }   // 取虚部

private:
    double re_ = 0, im_ = 0;   // 实部和虚部
};

// 对称运算符（+、- 之类）写成普通函数，不要写成类的成员函数：
// 这样 1.5 + c 也能工作（左边也能自动转换）；写成成员的话，左边必须是 Complex 对象
Complex operator+(const Complex& a, const Complex& b)
{
    return Complex(a.real() + b.real(), a.imag() + b.imag());   // 实部加实部，虚部加虚部
}

// << 输出运算符只能写成普通函数：因为符号左边是 std::ostream（也就是 cout 的类型），不是我们的类
std::ostream& operator<<(std::ostream& os, const Complex& c)
{
    // 输出成 1+2i 这种样子：虚部 >= 0 时前面补个 + 号，负数自带 - 号
    return os << c.real() << (c.imag() >= 0 ? "+" : "") << c.imag() << "i";
}

// ============================================================
// 二、RAII：让对象替你管理资源（文件/锁/时间），离开作用域自动收尾
// ============================================================

// 1) 文件句柄：创建对象时打开文件，对象销毁时自动关闭（不用记得写 close）
class FileHandle {
public:
    explicit FileHandle(const std::string& path) : file_(path)   // 构造时尝试打开文件
    {
        if (!file_) throw std::runtime_error("打不开文件: " + path);   // 打开失败就报错
        std::cout << "  [FileHandle] 已打开 " << path << "\n";
    }
    ~FileHandle() { std::cout << "  [FileHandle] 自动关闭\n"; }   // 析构函数里不要抛异常
    std::ostream& stream() { return file_; }   // 把文件流交出去，方便往里面写内容
private:
    std::ofstream file_;   // 真正的文件输出流对象
};

// 2) 锁守卫：构造时加锁，析构时解锁（标准库的 std::lock_guard 就是这种思路）
class MutexGuard {
public:
    explicit MutexGuard(std::mutex& m) : m_(m) { m_.lock(); }   // 构造：立刻加锁
    ~MutexGuard() { m_.unlock(); }                              // 析构：自动解锁
    MutexGuard(const MutexGuard&) = delete;             // 禁止拷贝：锁不能被复制成两份
    MutexGuard& operator=(const MutexGuard&) = delete;  // 也禁止赋值
private:
    std::mutex& m_;   // 引用：记住解锁时要解哪把锁
};

// 3) 计时器：创建时记下开始时间，销毁时打印中间过了多少时间
class Timer {
public:
    // 下面这句：name_ 是计时器的名字，start_ 记下「现在」这个时刻
    explicit Timer(std::string name) : name_(std::move(name)), start_(std::chrono::steady_clock::now()) {}
    ~Timer()
    {
        // 用「现在」减去「开始时刻」，再换算成微秒
        auto ms = std::chrono::duration_cast<std::chrono::microseconds>(
                      std::chrono::steady_clock::now() - start_).count();
        std::cout << "  [Timer] " << name_ << " 耗时 " << ms << " 微秒\n";
    }
private:
    std::string name_;                             // 计时器名字
    std::chrono::steady_clock::time_point start_;  // 开始的时刻
};

int main()
{
    std::cout << "=== 运算符重载 ===\n";
    Complex a(1, 2), b(3, -1);   // a = 1+2i，b = 3-1i
    std::cout << "a = " << a << "  b = " << b << "\n";   // 靠重载的 << 直接打印
    std::cout << "a+b = " << (a + b) << "\n";
    Complex c = a;   // 拷贝一份给 c
    c += b;          // 用重载的 +=
    std::cout << "c=a; c+=b → " << c << "\n";
    std::cout << "c[0]=" << c[0] << " c[1]=" << c[1] << "\n";   // [0] 实部，[1] 虚部

    std::cout << "\n=== RAII 文件句柄 ===\n";
    {
        FileHandle fh("/tmp/_raii_demo.txt");   // 进入大括号：构造对象，文件被打开
        fh.stream() << "RAII 写文件，不用手动 close\n";   // 往文件里写一句话
    }   // 大括号一出，fh 自动析构：文件关闭并写入磁盘

    std::cout << "\n=== RAII 锁守卫 ===\n";
    std::mutex mtx;   // 一把互斥锁（同一时刻只允许一个线程进去）
    {
        MutexGuard g(mtx);   // 构造：加锁
        std::cout << "  拿到锁，临界区执行中\n";
    }   // 自动解锁
    std::cout << "  已解锁\n";

    std::cout << "\n=== RAII 计时器 ===\n";
    {
        Timer t("空转 10 万次");   // 开始计时，名字叫「空转 10 万次」
        volatile long sum = 0;     // volatile：防止编译器把整个空循环优化掉
        for (int i = 0; i < 100000; ++i) sum += i;   // 空转 10 万次，看看要多久
        (void)sum;                 // 装作用一下 sum，消除「变量没被使用」的警告
    }   // 析构时打印耗时

    std::cout << "\n核心思想：资源释放写在析构函数里，就不怕提前 return 或抛异常\n";
    return 0;
}
