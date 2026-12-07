// ============================================================
// 02_loops.cpp —— 三种循环、范围 for、循环不变量的写法
// ============================================================
#include <iostream>
#include <vector>
#include <string>

int main()
{
    // ---------- 1. for：次数已知 ----------
    std::cout << "1..5 的平方: ";
    for (int i = 1; i <= 5; ++i) std::cout << i * i << " ";
    std::cout << "\n";

    // ---------- 2. while：条件驱动 ----------
    // 求 3 的幂，直到超过 1000
    int n = 1, cnt = 0;
    while (n <= 1000) { n *= 3; ++cnt; }
    std::cout << "3 的幂超过 1000 需要 " << cnt << " 次，值=" << n << "\n";

    // ---------- 3. do-while：至少执行一次（经典用途：输入校验）----------
    int input = 0;
    int tries = 0;
    do {
        ++tries;
        // 为了演示不阻塞，这里模拟 3 次后给出合法值
        input = (tries >= 3) ? 42 : -1;
        std::cout << "  第 " << tries << " 次尝试，读到 " << input << "\n";
    } while (input < 0 || input > 100);
    std::cout << "最终接受输入 " << input << "\n";

    // ---------- 4. 范围 for：遍历容器最不容易出错 ----------
    std::vector<std::string> langs{"C", "C++", "Rust", "Go"};

    std::cout << "\n拷贝遍历（改不动原容器）: ";
    for (auto s : langs) { s += "?"; std::cout << s << " "; }

    std::cout << "\n引用遍历（能改原容器）: ";
    for (auto& s : langs) s += "!";
    for (const auto& s : langs) std::cout << s << " ";
    std::cout << "\n";

    // ---------- 5. 循环里的常见错误 ----------
    // 错误示范1：无符号倒序死循环（只在注释里写，不真跑）
    //   for (unsigned i = 3; i >= 0; --i) { ... }   // 永远成立

    // 正确写法：用 int，或者用"半开区间 + 反向迭代器"
    std::cout << "\n倒序输出: ";
    for (int i = static_cast<int>(langs.size()) - 1; i >= 0; --i)
        std::cout << langs[i] << " ";
    std::cout << "\n";

    // 错误示范2：循环里频繁 size()（对 vector 无害，但对某些容器是 O(n)）
    // 小技巧：量级大时把 size 提到循环外；std::size(v) 更通用
    std::cout << "容器大小: " << std::size(langs) << "\n";

    // ---------- 6. 嵌套循环 + 提前退出 ----------
    bool found = false;
    for (int i = 0; i < 5 && !found; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (i * j == 6) { std::cout << "找到 i=" << i << " j=" << j << "\n"; found = true; break; }
        }
    }
    return 0;
}