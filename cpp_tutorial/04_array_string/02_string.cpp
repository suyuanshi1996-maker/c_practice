// ============================================================
// 02_string.cpp —— C 字符串与 std::string 的对比和互操作
// ============================================================
#include <iostream>
#include <string>
#include <cstring>      // strlen/strcpy/strcmp
#include <string_view>

int main()
{
    // ---------- 1. C 风格字符串：本质是 char 数组 + '\0' 结尾 ----------
    char buf[16] = "hello";                 // 实际占 6 字节（含 '\0'）
    std::cout << "buf = " << buf << "  strlen = " << std::strlen(buf)
              << "  sizeof = " << sizeof(buf) << "\n";

    // 三个致命坑：
    //   char a[5] = "hello";       // 装不下 '\0'，编译警告/UB
    //   strcpy(buf, 很长的字符串);  // 缓冲区溢出
    //   strlen(nullptr);           // 段错误

    // 安全版本：strncpy 要手动补 '\0'，snprintf 更好用
    char safe[16];
    std::snprintf(safe, sizeof(safe), "%s-%d", "id", 42);
    std::cout << "snprintf 结果: " << safe << "\n";

    // ---------- 2. std::string：自动管理内存 ----------
    std::string s = "C++";
    s += " 从入门到入土";                  // 追加
    std::cout << "\ns = " << s << "  size = " << s.size() << "\n";

    // 查找与截取
    auto pos = s.find("入门");
    if (pos != std::string::npos)
        std::cout << "找到「入门」在位置 " << pos << "，子串 = " << s.substr(pos, 6) << "\n";

    // 前缀/后缀判断（C++20）
    std::cout << "以 C++ 开头? " << s.starts_with("C++")
              << "  以 入土 结尾? " << s.ends_with("入土") << "\n";

    // 替换、删除、插入
    std::string t = "I like Java";
    t.replace(t.find("Java"), 4, "C++");
    std::cout << "替换后: " << t << "\n";

    // ---------- 3. 与 C 接口互操作 ----------
    const char* cstr = s.c_str();          // 拿只读 C 字符串
    std::cout << "\nc_str() = " << cstr << "  长度 " << std::strlen(cstr) << "\n";
    std::cout << "注意：c_str() 的指针在 s 被修改后就失效了\n";

    // 反过来：C 字符串 → std::string 直接构造（会拷贝）
    const char* raw = "raw text";
    std::string owned(raw);
    std::cout << "从 C 字符串构造: " << owned << "\n";

    // ---------- 4. string_view：不拷贝的只读视图（C++17）----------
    // 传参用它，避免 "const std::string&" 遇到字面量时的隐式构造
    auto show = [](std::string_view sv) {
        std::cout << "  view[" << sv.size() << "]: " << sv << "\n";
    };
    show("字面量直接传，零拷贝");
    show(std::string("std::string 也能传"));

    // ---------- 5. 字符分类与转换 ----------
    std::string mixed = "Hello World 123";
    int upper = 0, digit = 0, space = 0;
    for (unsigned char ch : mixed) {       // 注意用 unsigned char，避免负值 UB
        if (std::isupper(ch)) ++upper;
        if (std::isdigit(ch)) ++digit;
        if (std::isspace(ch)) ++space;
    }
    std::cout << "\n大写字母 " << upper << " 个，数字 " << digit
              << " 个，空格 " << space << " 个\n";
    return 0;
}