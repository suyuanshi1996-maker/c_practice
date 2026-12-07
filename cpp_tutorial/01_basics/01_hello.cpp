// ============================================================
// 01_hello.cpp —— 第一个程序：把编译、链接、运行这条链路走通
// 编译：g++ -std=c++20 -g -Wall 01_hello.cpp -o hello && ./hello
// ============================================================
#include <iostream>   // 标准输入输出流库，std::cout 在这里
#include <string>     // std::string

// 程序的唯一入口。返回 0 表示"正常结束"，非 0 表示出错（shell 里 echo $? 能看到）
// 两种合法写法：
//   int main()
//   int main(int argc, char* argv[])
int main()
{
    // std::cout 是"标准输出"流对象，<< 是流插入运算符（不是位移！）
    // \n 比 std::endl 快：endl 会额外强制刷新缓冲区
    std::cout << "Hello, C++!\n";

    // 字符串字面量后面加 s，就得到 std::string（需要 using namespace std::string_literals）
    using namespace std::string_literals;
    std::string who = "从入门到入土"s;
    std::cout << "本教程：" << who << "\n";

    // 变量声明 + 初始化。推荐"花括号初始化"，它能防窄化转换：
    //   int x{3.9};  // 编译报错，好过悄悄截断成 3
    int year{2026};
    double pi{3.14159};

    // 输出多种类型，cout 会自动按类型格式化
    std::cout << "year = " << year << ", pi = " << pi << "\n";

    // sizeof 是编译期运算符，返回字节数，类型是 size_t（无符号）
    std::cout << "int 占 " << sizeof(int) << " 字节，size_t 占 "
              << sizeof(std::size_t) << " 字节\n";

    return 0;   // 写不写都行，main 默认返回 0
}