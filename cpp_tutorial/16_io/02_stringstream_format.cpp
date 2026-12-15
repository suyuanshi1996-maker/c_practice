// ============================================================
// 02_stringstream_format.cpp —— stringstream 解析、格式控制、std::format
// ============================================================
#include <iostream>
#include <sstream>   // stringstream：把字符串当成流，能读也能写
#include <iomanip>   // 格式控制：宽度、精度、十六进制等
#include <string>
#include <vector>
// 下面先检查编译器有没有 <format> 头文件，有就打开 std::format 演示
#if __has_include(<format>)
#include <format>
#define HAS_FORMAT 1
#else
#define HAS_FORMAT 0
#endif

int main()
{
    // ---------- 1. 用 stringstream 解析字符串：失败不抛异常 ----------
    std::cout << "=== 解析 ===\n";
    std::istringstream iss("张三 25 88.5");   // 把一段文字包成输入流
    std::string name; int age; double score;
    if (iss >> name >> age >> score)   // 按空格依次读进各种类型
        std::cout << "  解析成功: " << name << " " << age << " " << score << "\n";

    std::istringstream bad("abc 25");
    int n;
    // 把 abc 当整数读会失败，流进入失败状态，判断结果就是 false
    std::cout << "  解析 \"abc\" 为 int: " << (bad >> n ? "成功" : "失败（把 abc 当整数，失败）") << "\n";

    // ---------- 2. 拆一行 CSV（逗号分隔的数据）----------
    std::cout << "\n=== 拆 CSV ===\n";
    std::string line = "1,张三,95,优秀";
    std::istringstream ls(line);
    std::string field;
    std::vector<std::string> fields;
    while (std::getline(ls, field, ',')) fields.push_back(field);   // 遇到逗号切一段
    std::cout << "  " << fields.size() << " 个字段: ";
    for (const auto& f : fields) std::cout << "[" << f << "] ";
    std::cout << "\n";

    // ---------- 3. 把数字变成字符串 ----------
    std::cout << "\n=== 数值 → 字符串 ===\n";
    std::ostringstream oss;   // 输出用的字符串流：像写文件一样往里写
    oss << "值=" << 42 << " 浮点=" << 3.14159 << " 十六进制=" << std::hex << 255;
    std::cout << "  " << oss.str() << "\n";   // str() 取出拼好的字符串

    // 精度控制
    std::ostringstream p;
    // fixed 表示固定小数位，setprecision(2) 表示保留 2 位 → 3.14
    p << std::fixed << std::setprecision(2) << 3.14159;
    std::cout << "  fixed + setprecision(2) = " << p.str() << "\n";
    std::ostringstream p2;
    p2 << std::setprecision(4) << 3.14159;      // 没加 fixed 时是「总共 4 位有效数字」
    std::cout << "  setprecision(4) 有效数字 = " << p2.str() << "\n";

    // ---------- 4. 进制与对齐填充 ----------
    std::cout << "\n=== 进制与填充 ===\n";
    // hex 切到十六进制，dec 切回十进制
    std::cout << "  hex: " << std::hex << 255 << std::dec << "\n";
    // oct 切到八进制，dec 切回十进制
    std::cout << "  oct: " << std::oct << 64 << std::dec << "\n";
    // setw(6) 让宽度凑满 6，setfill('0') 让不够的地方用 0 补
    std::cout << "  补零: " << std::setw(6) << std::setfill('0') << 42 << "\n";
    // left 靠左对齐，setw(8) 是总宽度 8
    std::cout << "  左对齐: [" << std::left << std::setw(8) << "abc" << "]\n";
    // right 靠右对齐
    std::cout << "  右对齐: [" << std::right << std::setw(8) << "abc" << "]\n";
    std::cout << std::setfill(' ');             // 把填充字符恢复成默认的空格

    // ---------- 5. 表格对齐打印 ----------
    std::cout << "\n=== 表格 ===\n";
    struct Row { std::string name; int qty; double price; };   // 一行：名称、数量、单价
    std::vector<Row> rows{{"苹果", 10, 3.5}, {"香蕉", 3, 12.25}, {"西瓜", 1, 88.0}};

    // 表头：名称左对齐，数字右对齐
    std::cout << "  " << std::left << std::setw(8) << "名称"
              << std::right << std::setw(6) << "数量" << std::setw(10) << "单价" << "\n";
    for (const auto& r : rows) {
        std::cout << "  " << std::left << std::setw(8) << r.name
                  << std::right << std::setw(6) << r.qty
                  << std::setw(10) << std::fixed << std::setprecision(2) << r.price << "\n";
    }

    // ---------- 6. std::format：C++20 的格式化输出（像 Python 的 f-string）----------
    std::cout << "\n=== std::format ===\n";
#if HAS_FORMAT
    // {} 是占位符，按顺序用后面的参数填进去
    std::cout << "  " << std::format("姓名={} 年龄={:03d} 分数={:.2f}", name, age, score) << "\n";
    // {0}、{1} 是带编号的占位符，可以重复使用同一个参数
    std::cout << "  " << std::format("{0} {1} {0}", "重复", "参数") << "\n";
    // :#x 输出带 0x 前缀的十六进制，:#b 输出二进制
    std::cout << "  " << std::format("十六进制 {:#x}，二进制 {:#b}", 255, 5) << "\n";
#else
    std::cout << "  当前标准库不支持 <format>（g++ 13+ 且 libstdc++ 新版本才完整支持）\n";
    std::cout << "  用 ostringstream 等价实现: " << name << " " << age << " " << score << "\n";
#endif

    std::cout << "\n=== 选型建议 ===\n"
              << "  日志/拼字符串：std::format（C++20）或 ostringstream\n"
              << "  高性能且类型确定：snprintf\n"
              << "  解析不定格式文本：stringstream + getline 分隔\n";
    return 0;
}
