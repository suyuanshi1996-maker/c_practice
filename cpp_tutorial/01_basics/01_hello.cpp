// ============================================================
// 01_hello.cpp —— 第一个 C++ 程序：跑通「写代码 → 编译 → 运行」
// 自己编译运行：g++ -std=c++20 -g -Wall 01_hello.cpp -o hello && ./hello
// ============================================================
#include <iostream>   // 输入输出工具箱，std::cout 就在这里
#include <string>     // 字符串工具箱，std::string 在这里

// 程序唯一的入口，从 main 开始往下执行；返回 0 表示正常结束，非 0 表示出错
// （也可以写成 int main(int argc, char* argv[]) 来接收命令行参数）
int main()
{
    // cout 是往屏幕上输出，<< 是「把内容塞进去」的符号，不是数学里的左移
    // \n 表示换行；它比 endl 快，因为 endl 还会额外强制刷新缓冲区
    std::cout << "Hello, C++!\n";   // 打印 Hello, C++! 并换行

    // 下面这行打开「字符串后缀」功能：字符串后面写个 s，类型就变成 std::string
    using namespace std::string_literals;
    std::string who = "从入门到入土"s;   // 存一段文字，后面的 s 让它变成 std::string
    std::cout << "本教程：" << who << "\n";   // << 可以连着写，把多段内容拼起来输出

    // 推荐用花括号初始化：类型对不上会直接编译报错（比如 int x{3.9} 编不过），
    // 比悄悄把 3.9 截成 3 安全得多，能帮你早点发现 bug
    int year{2026};        // 整数
    double pi{3.14159};    // 带小数的数（双精度浮点数）

    // cout 会自动按类型显示：整数显示成整数，小数显示成小数
    std::cout << "year = " << year << ", pi = " << pi << "\n";

    // sizeof(类型) 算出这个类型占多少字节（1 字节 = 8 个二进制位）
    std::cout << "int 占 " << sizeof(int) << " 字节，size_t 占 "
              << sizeof(std::size_t) << " 字节\n";

    return 0;   // 返回 0 告诉系统「一切正常」；main 里不写也默认返回 0
}
