// ============================================================
// 01_fstream.cpp —— 文本/二进制文件读写、错误处理、逐行统计
// ============================================================
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <filesystem>

namespace fs = std::filesystem;

int main()
{
    const std::string txt = "/tmp/_io_demo.txt";
    const std::string bin = "/tmp/_io_demo.bin";

    // ---------- 1. 写文本 ----------
    std::cout << "=== 写文本 ===\n";
    {
        std::ofstream out(txt);              // 默认截断
        if (!out) { std::cerr << "打开失败\n"; return 1; }

        out << "第一行: hello\n";
        out << "第二行: 42 3.14\n";
        out << "第三行: apple banana apple\n";
        out.flush();                          // 立刻落盘
        std::cout << "  已写入 " << txt << "\n";
    }                                     // 析构时自动 close

    // ---------- 2. 一次读完（小文件可以）----------
    std::cout << "\n=== 一次读完 ===\n";
    {
        std::ifstream in(txt);
        if (!in) { std::cerr << "  文件不存在\n"; return 1; }
        std::string all((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        std::cout << "  共 " << all.size() << " 字节\n";
        std::cout << "  内容:\n";
        std::cout << all;
    }

    // ---------- 3. 逐行读 + 统计 ----------
    std::cout << "\n=== 逐行统计 ===\n";
    {
        std::ifstream in(txt);
        std::string line;
        int line_no = 0;
        std::map<std::string, int> word_count;

        while (std::getline(in, line)) {
            ++line_no;
            std::istringstream iss(line);
            std::string word;
            while (iss >> word) ++word_count[word];
        }
        std::cout << "  行数 = " << line_no << "\n";
        std::cout << "  出现最多的词:\n";
        std::string top; int top_n = 0;
        for (const auto& [w, c] : word_count)
            if (c > top_n) { top = w; top_n = c; }
        std::cout << "    \"" << top << "\" 出现 " << top_n << " 次\n";
    }

    // ---------- 4. 追加模式 ----------
    std::cout << "\n=== 追加 ===\n";
    {
        std::ofstream app(txt, std::ios::app);
        app << "第四行: 追加进来的\n";
        std::cout << "  已追加一行\n";
    }

    // ---------- 5. 二进制读写：只对 POD 安全 ----------
    std::cout << "\n=== 二进制 ===\n";
    {
        struct Header { int version; int count; double scale; };   // 全是 POD
        Header h{1, 100, 0.5};

        std::ofstream out(bin, std::ios::binary);
        out.write(reinterpret_cast<const char*>(&h), sizeof(h));
        out.close();

        Header r{};
        std::ifstream in(bin, std::ios::binary);
        in.read(reinterpret_cast<char*>(&r), sizeof(r));
        std::cout << "  读回: version=" << r.version << " count=" << r.count
                  << " scale=" << r.scale << "\n";
        std::cout << "  ⚠ 含 std::string/指针的结构体不能这样写，必须序列化成 (长度+内容)\n";
    }

    // ---------- 6. 错误处理的正确姿势 ----------
    std::cout << "\n=== 打开不存在的文件 ===\n";
    {
        std::ifstream in("/tmp/绝对不存在.txt");
        std::cout << "  ifstream 默认不抛异常，只是一个「打不开」的状态: "
                  << "is_open=" << in.is_open() << " good=" << in.good() << "\n";

        // 想让打不开就抛异常，显式开 exceptions
        try {
            std::ifstream strict;
            strict.exceptions(std::ifstream::failbit);
            strict.open("/tmp/绝对不存在.txt");
        } catch (const std::ios_base::failure& e) {
            std::cout << "  开了 exceptions() 才会抛: " << e.what() << "\n";
        }
    }

    // ---------- 7. filesystem 做文件管理（C++17）----------
    std::cout << "\n=== filesystem ===\n";
    std::cout << "  存在? " << fs::exists(txt) << "\n";
    std::cout << "  大小 = " << fs::file_size(txt) << " 字节\n";
    std::cout << "  扩展名 = " << fs::path(txt).extension() << "\n";
    std::cout << "  父目录 = " << fs::path(txt).parent_path() << "\n";

    // 清理
    fs::remove(txt);
    fs::remove(bin);
    std::cout << "  临时文件已清理\n";
    return 0;
}