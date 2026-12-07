// ============================================================
// 02_param_passing.cpp —— 值传递 vs 引用传递 vs 指针，性能差异看得见
// ============================================================
#include <iostream>
#include <string>
#include <vector>

// ---- 1. 值传递：拷贝一份，改不动外面 ----
void by_value(int x)        { x = 100; }
void by_value_str(std::string s) { s += "!!"; }

// ---- 2. 引用传递：就是外面那个对象 ----
void by_ref(int& x)         { x = 100; }

// ---- 3. 常引用：不拷贝也不让改，只读大对象的标准写法 ----
void by_cref(const std::string& s) { std::cout << "  常引用读到: " << s << "\n"; }

// ---- 4. 指针：拷贝的是地址，能改指向的内容，也可能为空 ----
void by_ptr(int* p)
{
    if (!p) { std::cout << "  收到空指针，安全返回\n"; return; }
    *p = 200;
}

int main()
{
    int a = 1, b = 1, c = 1;

    by_value(a);
    by_ref(b);
    by_ptr(&c);

    std::cout << "值传递后 a = " << a << "（没变）\n";
    std::cout << "引用后   b = " << b << "（被改成 100）\n";
    std::cout << "指针后   c = " << c << "（被改成 200）\n";

    std::string s = "hello";
    by_value_str(s);
    std::cout << "\n字符串值传递后 s = " << s << "（没变，但拷了一份）\n";
    by_cref(s);

    by_ptr(nullptr);        // 空指针必须判空

    // ---- 5. 为什么大对象别值传递：拷贝成本 ----
    std::vector<int> big(1'000'000, 1);

    auto takes_ref = [](const std::vector<int>& v) { return v.size(); };
    auto takes_val = [](std::vector<int> v)          { return v.size(); };

    std::cout << "\n一百万个 int：\n";
    std::cout << "  传引用返回 " << takes_ref(big) << "（零拷贝）\n";
    std::cout << "  传值   返回 " << takes_val(big) << "（拷了 4MB）\n";

    // ---- 6. 什么时候"传值"反而对：要拿一份副本自己改 ----
    auto normalize = [](std::string s) {
        for (auto& ch : s) ch = static_cast<char>(std::tolower(ch));
        return s;                       // 返回时靠移动语义，不额外拷贝（见 14 章）
    };
    std::cout << "\nnormalize(\"HeLLo\") = " << normalize("HeLLo") << "\n";
    return 0;
}