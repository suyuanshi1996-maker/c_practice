// ============================================================
// 03_输入输出.cpp —— 屏幕输入输出：为什么有时「读不到输入」、回车去哪了
// 运行：./a 然后按提示输入（也可以 echo "..." | ./a 直接把数据喂给它）
// ============================================================
#include <iostream>
#include <string>
#include <limits>

int main()
{
    std::string name;   // 用来存名字（一段文字）
    int age = 0;        // 用来存年龄（整数）

    // cin >> 会跳过开头的空格和回车，碰到空格就停 —— 所以读不了带空格的一整行
    std::cout << "请输入姓名（不带空格）和年龄，空格分隔: ";
    std::cin >> name >> age;   // 从键盘读入名字和年龄，用空格或回车隔开

    // 检查刚才读输入有没有成功 —— 真实项目里这步必须做
    if (!std::cin) {
        // 没有输入（比如被重定向到 /dev/null）或者格式不对，友好退出就行，不当成严重错误
        std::cout << "[提示] 没读到有效输入，跳过演示（这是交互式案例，手动运行请按提示输入）\n";
        return 0;
    }
    std::cout << "你好 " << name << "，明年你 " << (age + 1) << " 岁\n";

    // ---- 经典大坑：刚才 >> 读完后，回车符还留在输入缓冲区里，
    //      不清理掉的话，下面的 getline 会立刻读到空字符串返回 ----
    // ignore 的作用：把缓冲区里的内容一直扔掉，直到遇到换行符为止
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string line;   // 用来存接下来读到的整行文字
    std::cout << "\n随便输入一整行（可带空格）: ";
    if (std::getline(std::cin, line)) {   // getline 一次读一整行，空格也会一起读进来
        // line.size() 表示这行文字一共有几个字符
        std::cout << "你输入了 " << line.size() << " 个字符: [" << line << "]\n";
    }

    // ---- 格式控制：只影响后面的输出，不会永久改变设置 ----
    double v = 1234.5678;   // 一个带小数的数
    std::cout << "\n默认: " << v << "\n";
    std::cout.precision(8);                    // 设置只显示 8 位有效数字
    std::cout << "precision(8): " << v << "\n";

    // boolalpha：让布尔值（真/假）显示成 true/false，而不是 1/0
    std::cout << std::boolalpha << "1 == 1 → " << (1 == 1) << "\n";

    // cerr 不带缓冲，专门输出错误；clog 带缓冲，适合写运行日志
    std::cerr << "[stderr] 这行走的是错误流，2> 可以单独重定向\n";
    return 0;
}
