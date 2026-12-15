// ============================================================
// 02_string.cpp —— C 风格字符串与 std::string 的对比和互相转换
// ============================================================
#include <iostream>
#include <string>       // std::string：会自动管理内存的字符串
#include <cstring>      // C 字符串的老函数：strlen/strcpy/strcmp
#include <string_view>  // 只看不改、不拷贝的字符串视图

int main()
{
    // ---------- 1. C 风格字符串：本质就是 char 数组，末尾多放一个 '\0' 表示结束 ----------
    char buf[16] = "hello";   // 5 个字母 + 1 个 '\0' = 实际用了 6 字节
    // strlen 数到 '\0' 为止算长度，sizeof 是整个数组占的字节数
    std::cout << "buf = " << buf << "  strlen = " << std::strlen(buf)
              << "  sizeof = " << sizeof(buf) << "\n";

    // 三个会出大事的坑：
    //   char a[5] = "hello";       // 装不下结尾的 '\0'，编译警告/未定义行为
    //   strcpy(buf, 很长的字符串);  // 写爆缓冲区，覆盖旁边别的东西
    //   strlen(nullptr);           // 空指针，直接崩溃（段错误）

    // 安全写法：用 snprintf 指定最多写多少字节，超了会截断，不会写爆
    char safe[16];
    std::snprintf(safe, sizeof(safe), "%s-%d", "id", 42);   // 按格式拼成 "id-42" 写进 safe
    std::cout << "snprintf 结果: " << safe << "\n";

    // ---------- 2. std::string：内存自动管理，用起来省心 ----------
    std::string s = "C++";
    s += " 从入门到入土";                  // 直接拼在末尾，空间不够会自动扩大
    std::cout << "\ns = " << s << "  size = " << s.size() << "\n";

    // 查找与截取：find 返回位置下标，没找到会返回特殊标记 npos
    auto pos = s.find("入门");
    if (pos != std::string::npos)
        // 从 pos 开始取 6 个字符
        std::cout << "找到「入门」在位置 " << pos << "，子串 = " << s.substr(pos, 6) << "\n";

    // 判断开头/结尾（C++20 新功能）
    std::cout << "以 C++ 开头? " << s.starts_with("C++")
              << "  以 入土 结尾? " << s.ends_with("入土") << "\n";   // 1=是，0=否

    // 替换：找到 "Java" 的位置，把 4 个字符换成 "C++"
    std::string t = "I like Java";
    t.replace(t.find("Java"), 4, "C++");
    std::cout << "替换后: " << t << "\n";

    // ---------- 3. 和 C 语言接口互相转换 ----------
    const char* cstr = s.c_str();          // 拿到只读的 C 字符串指针
    std::cout << "\nc_str() = " << cstr << "  长度 " << std::strlen(cstr) << "\n";
    std::cout << "注意：c_str() 的指针在 s 被修改后就失效了\n";

    // 反过来：C 字符串 → std::string，可以直接构造（会把内容拷贝一份）
    const char* raw = "raw text";
    std::string owned(raw);
    std::cout << "从 C 字符串构造: " << owned << "\n";

    // ---------- 4. string_view：只看不改、不拷贝的「字符串窗口」（C++17）----------
    // 传参时用它，避免传字符串字面量时偷偷构造出一个 std::string
    auto show = [](std::string_view sv) {   // 就地定义的小函数，参数 sv 就是字符串视图
        std::cout << "  view[" << sv.size() << "]: " << sv << "\n";
    };
    show("字面量直接传，零拷贝");   // 直接传字面量，不产生拷贝
    show(std::string("std::string 也能传"));   // std::string 也能直接转成 string_view

    // ---------- 5. 字符分类与统计 ----------
    std::string mixed = "Hello World 123";
    int upper = 0, digit = 0, space = 0;
    // 用 unsigned char 遍历：字符分类函数遇到负值会出未定义行为，这样最保险
    for (unsigned char ch : mixed) {
        if (std::isupper(ch)) ++upper;   // 是大写字母就加 1
        if (std::isdigit(ch)) ++digit;   // 是数字就加 1
        if (std::isspace(ch)) ++space;   // 是空格就加 1
    }
    std::cout << "\n大写字母 " << upper << " 个，数字 " << digit
              << " 个，空格 " << space << " 个\n";
    return 0;
}
