// ============================================================
// 01_fstream.cpp —— 文本/二进制文件读写、错误处理、逐行统计
// ============================================================
#include <iostream>    // 屏幕输入输出
#include <fstream>     // 文件读写：ifstream 读文件，ofstream 写文件
#include <sstream>     // 把字符串当流用，方便拆词
#include <string>
#include <vector>
#include <map>         // 字典：键和值一一对应
#include <filesystem>  // 文件管理：判断存在、看大小、删文件

namespace fs = std::filesystem;   // 起个短别名，后面写 fs:: 省事

int main()
{
    const std::string txt = "/tmp/_io_demo.txt";   // 临时文本文件路径
    const std::string bin = "/tmp/_io_demo.bin";   // 临时二进制文件路径

    // ---------- 1. 写文本 ----------
    std::cout << "=== 写文本 ===\n";
    {   // 用大括号圈出一块范围：离开时 out 自动关闭文件
        std::ofstream out(txt);              // 打开文件准备写；默认会清空原有内容
        // 打不开（比如没权限）就打印错误并退出
        if (!out) { std::cerr << "打开失败\n"; return 1; }

        out << "第一行: hello\n";
        out << "第二行: 42 3.14\n";
        out << "第三行: apple banana apple\n";
        out.flush();                          // 马上把缓冲区里的内容写进磁盘
        std::cout << "  已写入 " << txt << "\n";
    }                                     // 离开大括号，out 析构并自动关闭文件

    // ---------- 2. 一次把整个文件读进来（小文件可以，大文件别这么干）----------
    std::cout << "\n=== 一次读完 ===\n";
    {
        std::ifstream in(txt);   // 打开文件准备读
        if (!in) { std::cerr << "  文件不存在\n"; return 1; }   // 打不开就报错退出
        // 用两个迭代器把文件里的字符从头搬到尾，拼成一个 string
        std::string all((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
        std::cout << "  共 " << all.size() << " 字节\n";
        std::cout << "  内容:\n";
        std::cout << all;
    }

    // ---------- 3. 逐行读 + 统计词频 ----------
    std::cout << "\n=== 逐行统计 ===\n";
    {
        std::ifstream in(txt);
        std::string line;
        int line_no = 0;   // 行计数器
        std::map<std::string, int> word_count;   // 每个单词 → 出现了几次

        while (std::getline(in, line)) {   // 每次读一行，读到文件尾就停
            ++line_no;
            std::istringstream iss(line);   // 把这一行包成流，方便按空格拆词
            std::string word;
            while (iss >> word) ++word_count[word];   // 每拆出一个词，次数加 1
        }
        std::cout << "  行数 = " << line_no << "\n";
        std::cout << "  出现最多的词:\n";
        std::string top; int top_n = 0;
        // 遍历字典，找出出现次数最多的那个词
        for (const auto& [w, c] : word_count)
            if (c > top_n) { top = w; top_n = c; }
        std::cout << "    \"" << top << "\" 出现 " << top_n << " 次\n";
    }

    // ---------- 4. 追加模式：在文件末尾接着写 ----------
    std::cout << "\n=== 追加 ===\n";
    {
        std::ofstream app(txt, std::ios::app);   // app 模式不会清空原内容
        app << "第四行: 追加进来的\n";
        std::cout << "  已追加一行\n";
    }

    // ---------- 5. 二进制读写：只对 POD（纯普通数据）安全 ----------
    std::cout << "\n=== 二进制 ===\n";
    {
        struct Header { int version; int count; double scale; };   // 只有普通数字，算 POD
        Header h{1, 100, 0.5};

        std::ofstream out(bin, std::ios::binary);   // 二进制模式：按字节原样写
        // 把 h 在内存里占的那几个字节，整块写进文件
        out.write(reinterpret_cast<const char*>(&h), sizeof(h));
        out.close();

        Header r{};   // 准备一个空对象来接收读回的数据
        std::ifstream in(bin, std::ios::binary);
        // 整块读回来，填进 r
        in.read(reinterpret_cast<char*>(&r), sizeof(r));
        std::cout << "  读回: version=" << r.version << " count=" << r.count
                  << " scale=" << r.scale << "\n";
        std::cout << "  ⚠ 含 std::string/指针的结构体不能这样写，必须序列化成 (长度+内容)\n";
    }

    // ---------- 6. 打开文件失败时该怎么处理 ----------
    std::cout << "\n=== 打开不存在的文件 ===\n";
    {
        std::ifstream in("/tmp/绝对不存在.txt");
        // 默认打不开文件不会抛异常，只会标记为「失败」状态，要自己检查
        std::cout << "  ifstream 默认不抛异常，只是一个「打不开」的状态: "
                  << "is_open=" << in.is_open() << " good=" << in.good() << "\n";

        // 想让失败就抛异常：打开前先打开 exceptions 开关
        try {
            std::ifstream strict;
            strict.exceptions(std::ifstream::failbit);   // 打开失败时抛异常
            strict.open("/tmp/绝对不存在.txt");
        } catch (const std::ios_base::failure& e) {
            std::cout << "  开了 exceptions() 才会抛: " << e.what() << "\n";
        }
    }

    // ---------- 7. filesystem：管理文件和目录（C++17）----------
    std::cout << "\n=== filesystem ===\n";
    std::cout << "  存在? " << fs::exists(txt) << "\n";
    std::cout << "  大小 = " << fs::file_size(txt) << " 字节\n";
    std::cout << "  扩展名 = " << fs::path(txt).extension() << "\n";   // 比如 .txt
    std::cout << "  父目录 = " << fs::path(txt).parent_path() << "\n";   // 所在文件夹

    // 清理刚才生成的临时文件
    fs::remove(txt);
    fs::remove(bin);
    std::cout << "  临时文件已清理\n";
    return 0;
}
