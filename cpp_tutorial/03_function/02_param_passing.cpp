// ============================================================
// 02_param_passing.cpp —— 值传递 vs 引用传递 vs 指针，差别看得见
// ============================================================
#include <iostream>
#include <string>
#include <vector>

// ---- 1. 值传递：把值复制一份传进去，函数里改的是复制品，外面不受影响 ----
void by_value(int x)        { x = 100; }          // 改的只是副本
void by_value_str(std::string s) { s += "!!"; }    // 字符串也是复制一份再改

// ---- 2. 引用传递：直接操作外面那个原对象 ----
void by_ref(int& x)         { x = 100; }          // 加了 &，改的就是外面的 b

// ---- 3. 常引用：不复制也不让改，只读，传递大对象的标准写法 ----
void by_cref(const std::string& s) { std::cout << "  常引用读到: " << s << "\n"; }

// ---- 4. 指针：复制的是地址，能顺着地址改原来的值，但可能是空的 ----
void by_ptr(int* p)
{
    if (!p) { std::cout << "  收到空指针，安全返回\n"; return; }   // 先检查，防止踩空
    *p = 200;                                                 // * 表示「顺着地址找到那个变量」
}

int main()
{
    int a = 1, b = 1, c = 1;   // 三个初始都为 1 的数，拿来对比

    by_value(a);    // 值传递：a 不会被改
    by_ref(b);      // 引用传递：b 会被改
    by_ptr(&c);     // 指针传递：把 c 的地址传进去

    std::cout << "值传递后 a = " << a << "（没变）\n";
    std::cout << "引用后   b = " << b << "（被改成 100）\n";
    std::cout << "指针后   c = " << c << "（被改成 200）\n";

    std::string s = "hello";
    by_value_str(s);   // 传进去的是复制品，所以 s 不变
    std::cout << "\n字符串值传递后 s = " << s << "（没变，但拷了一份）\n";
    by_cref(s);        // 常引用：直接读原字符串，不复制

    by_ptr(nullptr);   // 空指针必须判空，不然程序会崩

    // ---- 5. 为什么大对象别值传递：复制很费劲 ----
    std::vector<int> big(1'000'000, 1);   // 一百万个 1，大约占 4MB

    auto takes_ref = [](const std::vector<int>& v) { return v.size(); };   // 传引用：不复制
    auto takes_val = [](std::vector<int> v)          { return v.size(); };   // 传值：整份复制

    std::cout << "\n一百万个 int：\n";
    std::cout << "  传引用返回 " << takes_ref(big) << "（零拷贝）\n";
    std::cout << "  传值   返回 " << takes_val(big) << "（拷了 4MB）\n";

    // ---- 6. 什么时候「传值」反而更好：本来就需要一份副本自己改 ----
    auto normalize = [](std::string s) {   // 传值拿到一份自己的副本，随便改
        for (auto& ch : s) ch = static_cast<char>(std::tolower(ch));   // 逐个字符转成小写
        return s;                       // 返回时靠移动语义，不额外拷贝（见 14 章）
    };
    std::cout << "\nnormalize(\"HeLLo\") = " << normalize("HeLLo") << "\n";
    return 0;
}
