// ============================================================
// 03_io.cpp —— 标准输入输出：为什么会"读不到"、回车去哪了
// 运行：./a 然后按提示输入（也可以 echo "..." | ./a 喂数据）
// ============================================================
#include <iostream>
#include <string>
#include <limits>

int main()
{
    std::string name;
    int age = 0;

    // cin >> 会跳过前导空白，遇到空白就停 —— 所以它读不了带空格的整行
    std::cout << "请输入姓名（不带空格）和年龄，空格分隔: ";
    std::cin >> name >> age;

    // 检查输入是否成功：这是真实项目里必须做的
    if (!std::cin) {
        // 没有输入（例如被重定向为 /dev/null）或格式不对，直接友好退出，不当成致命错误
        std::cout << "[提示] 没读到有效输入，跳过演示（这是交互式案例，手动运行请按提示输入）\n";
        return 0;
    }
    std::cout << "你好 " << name << "，明年你 " << (age + 1) << " 岁\n";

    // ---- 经典大坑：>> 留下的换行符会让 getline 立刻返回空串 ----
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::string line;
    std::cout << "\n随便输入一整行（可带空格）: ";
    if (std::getline(std::cin, line)) {
        std::cout << "你输入了 " << line.size() << " 个字符: [" << line << "]\n";
    }

    // ---- 格式控制：只影响后续输出，不会永久改 ----
    double v = 1234.5678;
    std::cout << "\n默认: " << v << "\n";
    std::cout.precision(8);                    // 有效数字 8 位
    std::cout << "precision(8): " << v << "\n";

    // 用 std::boolalpha 让布尔输出 true/false 而不是 1/0
    std::cout << std::boolalpha << "1 == 1 → " << (1 == 1) << "\n";

    // cerr 无缓冲，专门输出错误；clog 有缓冲，用于日志
    std::cerr << "[stderr] 这行走的是错误流，2> 可以单独重定向\n";
    return 0;
}