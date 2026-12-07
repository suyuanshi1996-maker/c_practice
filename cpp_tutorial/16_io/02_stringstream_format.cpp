// ============================================================
// 02_stringstream_format.cpp —— stringstream 解析、格式控制、std::format
// ============================================================
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#if __has_include(<format>)
#include <format>
#define HAS_FORMAT 1
#else
#define HAS_FORMAT 0
#endif

int main()
{
    // ---------- 1. stringstream 解析：失败不抛异常 ----------
    std::cout << "=== 解析 ===\n";
    std::istringstream iss("张三 25 88.5");
    std::string name; int age; double score;
    if (iss >> name >> age >> score)
        std::cout << "  解析成功: " << name << " " << age << " " << score << "\n";

    std::istringstream bad("abc 25");
    int n;
    std::cout << "  解析 \"abc\" 为 int: " << (bad >> n ? "成功" : "失败（把 abc 当整数，失败）") << "\n";

    // ---------- 2. 拆一行 CSV ----------
    std::cout << "\n=== 拆 CSV ===\n";
    std::string line = "1,张三,95,优秀";
    std::istringstream ls(line);
    std::string field;
    std::vector<std::string> fields;
    while (std::getline(ls, field, ',')) fields.push_back(field);
    std::cout << "  " << fields.size() << " 个字段: ";
    for (const auto& f : fields) std::cout << "[" << f << "] ";
    std::cout << "\n";

    // ---------- 3. 数值转字符串 ----------
    std::cout << "\n=== 数值 → 字符串 ===\n";
    std::ostringstream oss;
    oss << "值=" << 42 << " 浮点=" << 3.14159 << " 十六进制=" << std::hex << 255;
    std::cout << "  " << oss.str() << "\n";

    // 精度控制
    std::ostringstream p;
    p << std::fixed << std::setprecision(2) << 3.14159;
    std::cout << "  fixed + setprecision(2) = " << p.str() << "\n";
    std::ostringstream p2;
    p2 << std::setprecision(4) << 3.14159;      // 有效数字 4 位
    std::cout << "  setprecision(4) 有效数字 = " << p2.str() << "\n";

    // ---------- 4. 进制与填充 ----------
    std::cout << "\n=== 进制与填充 ===\n";
    std::cout << "  hex: " << std::hex << 255 << std::dec << "\n";
    std::cout << "  oct: " << std::oct << 64 << std::dec << "\n";
    std::cout << "  补零: " << std::setw(6) << std::setfill('0') << 42 << "\n";
    std::cout << "  左对齐: [" << std::left << std::setw(8) << "abc" << "]\n";
    std::cout << "  右对齐: [" << std::right << std::setw(8) << "abc" << "]\n";
    std::cout << std::setfill(' ');             // 恢复默认

    // ---------- 5. 表格对齐打印 ----------
    std::cout << "\n=== 表格 ===\n";
    struct Row { std::string name; int qty; double price; };
    std::vector<Row> rows{{"苹果", 10, 3.5}, {"香蕉", 3, 12.25}, {"西瓜", 1, 88.0}};

    std::cout << "  " << std::left << std::setw(8) << "名称"
              << std::right << std::setw(6) << "数量" << std::setw(10) << "单价" << "\n";
    for (const auto& r : rows) {
        std::cout << "  " << std::left << std::setw(8) << r.name
                  << std::right << std::setw(6) << r.qty
                  << std::setw(10) << std::fixed << std::setprecision(2) << r.price << "\n";
    }

    // ---------- 6. std::format（C++20）----------
    std::cout << "\n=== std::format ===\n";
#if HAS_FORMAT
    std::cout << "  " << std::format("姓名={} 年龄={:03d} 分数={:.2f}", name, age, score) << "\n";
    std::cout << "  " << std::format("{0} {1} {0}", "重复", "参数") << "\n";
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