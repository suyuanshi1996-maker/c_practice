// ============================================================
// 02_loops.cpp —— 三种循环、范围 for、倒序循环的写法
// ============================================================
#include <iostream>
#include <vector>
#include <string>

int main()
{
    // ---------- 1. for 循环：知道要重复多少次时用 ----------
    std::cout << "1..5 的平方: ";
    for (int i = 1; i <= 5; ++i) std::cout << i * i << " ";   // i 从 1 到 5，打印 i 的平方
    std::cout << "\n";

    // ---------- 2. while 循环：只要条件还成立就一直转 ----------
    // 目标：不断乘以 3，直到结果超过 1000
    int n = 1, cnt = 0;                    // n 是当前的数，cnt 是乘了几次
    while (n <= 1000) { n *= 3; ++cnt; }   // 还没超过 1000 就继续乘 3 并计数
    std::cout << "3 的幂超过 1000 需要 " << cnt << " 次，值=" << n << "\n";

    // ---------- 3. do-while：先做一次，再看要不要继续（典型用途：输入校验）----------
    int input = 0;
    int tries = 0;                         // 试了几次
    do {
        ++tries;
        // 为了演示时不用等你手动输入，这里模拟第 3 次才给出一个合法值
        input = (tries >= 3) ? 42 : -1;
        std::cout << "  第 " << tries << " 次尝试，读到 " << input << "\n";
    } while (input < 0 || input > 100);    // 输入不合法就再来一次
    std::cout << "最终接受输入 " << input << "\n";

    // ---------- 4. 范围 for：挨个遍历容器里的元素，最不容易写错 ----------
    std::vector<std::string> langs{"C", "C++", "Rust", "Go"};   // 一串编程语言

    std::cout << "\n拷贝遍历（改不动原容器）: ";
    // 不加 & 的 auto s 只是复制了一份，改 s 不会影响原容器
    for (auto s : langs) { s += "?"; std::cout << s << " "; }

    std::cout << "\n引用遍历（能改原容器）: ";
    for (auto& s : langs) s += "!";                    // 加 & 表示直接操作原元素，真的改了
    for (const auto& s : langs) std::cout << s << " ";   // 只读不改，也不拷贝
    std::cout << "\n";

    // ---------- 5. 循环里的常见错误 ----------
    // 错误示范 1：无符号数倒着数会死循环（只在注释里写，不真跑）
    //   for (unsigned i = 3; i >= 0; --i) { ... }   // i 永远 >= 0，条件永远成立

    // 正确写法：用 int，或者用「半开区间 + 反向迭代器」
    std::cout << "\n倒序输出: ";
    for (int i = static_cast<int>(langs.size()) - 1; i >= 0; --i)   // 从最后一个下标往回数
        std::cout << langs[i] << " ";
    std::cout << "\n";

    // 错误示范 2：在循环条件里反复调用 size()（对 vector 没影响，但有些容器每次都很慢）
    // 小技巧：循环次数多时先把 size 存到外面；std::size(v) 写法更通用
    std::cout << "容器大小: " << std::size(langs) << "\n";

    // ---------- 6. 嵌套循环 + 提前退出 ----------
    bool found = false;                    // 找到了就设成 true
    for (int i = 0; i < 5 && !found; ++i) {        // 还没找到才继续外层循环
        for (int j = 0; j < 5; ++j) {
            // 找到 i*j==6 的组合，打印并标记已找到，然后跳出内层循环
            if (i * j == 6) { std::cout << "找到 i=" << i << " j=" << j << "\n"; found = true; break; }
        }
    }
    return 0;
}
