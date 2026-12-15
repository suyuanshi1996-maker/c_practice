// ============================================================
// main.cpp —— 命令行菜单（只负责输入输出，业务逻辑全在 StudentManager）
// 构建：cmake -S . -B build && cmake --build build -j && ./build/student_manager
// ============================================================
#include "student.h"

#include <iomanip>   // 控制输出格式，比如 setw 设置列宽、setprecision 设置小数位
#include <iostream>  // 屏幕输入输出
#include <limits>    // 数字类型的边界值
#include <string>    // 字符串

using school::Student;          // 把这两个名字引进来，后面就不用写 school:: 前缀
using school::StudentManager;

// ---------- 输入辅助：读一整行再自己解析，避免输入格式把 cin 弄坏 ----------
int read_int(const std::string& prompt)
{
    while (true) {   // 一直问到用户输入合法为止
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return -1;   // 读不到（比如输入结束）就返回 -1
        try { return std::stoi(line); }                 // 把这一行转成整数
        catch (...) { std::cout << "  请输入合法整数\n"; }   // 转不了就提示并重试
    }
}

double read_double(const std::string& prompt)
{
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return 0.0;
        try { return std::stod(line); }                  // 把这一行转成小数
        catch (...) { std::cout << "  请输入合法数字\n"; }
    }
}

void print_student(const Student& s)
{
    // setw(N) 设置这一项输出占 N 个字符宽，让列对齐好看
    std::cout << "  " << std::setw(6) << s.id << "  " << std::setw(10) << s.name << "  成绩: ";
    // fixed + setprecision(1)：让每个成绩都按 1 位小数显示
    for (double x : s.scores) std::cout << std::fixed << std::setprecision(1) << x << " ";
    // 三元运算符「条件 ? 结果A : 结果B」：条件成立选 A，否则选 B
    std::cout << " 总分 " << s.total() << " 均分 " << std::setprecision(2) << s.average()
              << (s.passed() ? "  通过" : "  未通过") << "\n";
}

void print_ranking(const StudentManager& mgr, const std::vector<int>& ids, const std::string& title)
{
    std::cout << "\n  【" << title << "】\n";
    int rank = 1;   // 名次计数
    for (int id : ids) {
        const Student* s = mgr.find(id);
        if (!s) continue;   // 找不到就跳过
        std::cout << "  第 " << rank++ << " 名: ";
        print_student(*s);
    }
    if (ids.empty()) std::cout << "  （无数据）\n";
}

int main()
{
    StudentManager mgr;   // 创建管理器对象，它是整个系统的核心

    // 预置几条数据，方便直接看效果
    try {
        mgr.add({1001, "张三", {92, 85, 78}});   // 花括号里依次是 学号、姓名、成绩列表
        mgr.add({1002, "李四", {66, 72, 59}});
        mgr.add({1003, "王五", {88, 91, 95}});
        mgr.add({1004, "赵六", {55, 60, 61}});
    } catch (const std::exception& e) {   // 如果添加失败，打印原因
        std::cerr << "初始化数据失败: " << e.what() << "\n";
    }

    std::cout << "===== 学生成绩管理系统 =====\n";
    std::cout << "已预置 4 条数据。\n";

    while (true) {   // 死循环：菜单一直显示，直到用户选 0 退出
        std::cout << "\n1) 列出全部  2) 添加  3) 删除  4) 按学号查  5) 按姓名查\n"
                  << "6) 总分排名  7) 单科排名  8) 统计  9) 保存 CSV  10) 读取 CSV  0) 退出\n";
        int choice = read_int("请选择: ");

        try {   // 整个操作包在 try 里，出异常（比如学号重复）会跳到下面的 catch
            switch (choice) {   // 根据输入的数字决定做哪件事
            case 1:
                std::cout << "\n  【全部学生】共 " << mgr.size() << " 人\n";
                for (const auto& [id, s] : mgr.all()) print_student(s);   // 逐个打印
                break;

            case 2: {
                Student s;   // 先准备好一个空学生，逐项填数据
                s.id = read_int("  学号: ");
                std::cout << "  姓名: ";
                std::getline(std::cin, s.name);   // 读一整行（姓名里可以有空格）
                int n = read_int("  科目数: ");
                for (int i = 0; i < n; ++i)
                    s.scores.push_back(read_double("  第 " + std::to_string(i + 1) + " 科成绩: "));
                mgr.add(s);   // 交给管理器保存；学号重复会抛异常
                std::cout << "  添加成功\n";
                break;
            }

            case 3: {
                int id = read_int("  要删除的学号: ");
                std::cout << (mgr.remove(id) ? "  已删除\n" : "  学号不存在\n");   // 删除结果提示
                break;
            }

            case 4: {
                int id = read_int("  学号: ");
                if (const Student* s = mgr.find(id)) print_student(*s);   // 找到就打印
                else std::cout << "  没找到\n";
                break;
            }

            case 5: {
                std::cout << "  姓名关键词: ";
                std::string kw;
                std::getline(std::cin, kw);
                auto hits = mgr.find_by_name(kw);   // 找出名字里包含关键词的所有人
                std::cout << "  命中 " << hits.size() << " 条\n";
                for (const auto& s : hits) print_student(s);
                break;
            }

            case 6:
                print_ranking(mgr, mgr.rank_by_total(), "按总分排名");
                break;

            case 7: {
                int idx = read_int("  科目下标（从 0 开始）: ");
                print_ranking(mgr, mgr.rank_by_subject(static_cast<std::size_t>(idx)),
                              "按第 " + std::to_string(idx) + " 科排名");
                break;
            }

            case 8: {
                auto st = mgr.stats();   // 拿到统计结果
                // 通过率存的是 0~1 的小数，乘 100 再拼上 % 就是百分比
                std::cout << "\n  【统计】\n"
                          << "  人数     = " << st.count << "\n"
                          << "  平均总分 = " << std::fixed << std::setprecision(2) << st.average_total << "\n"
                          << "  最高总分 = " << st.highest_total << "\n"
                          << "  通过率   = " << st.pass_rate * 100 << "%\n";
                break;
            }

            case 9:
                mgr.save_csv("students.csv");   // 存到当前目录的 students.csv
                std::cout << "  已保存到 students.csv\n";
                break;

            case 10:
                mgr.load_csv("students.csv");   // 从 students.csv 读回来
                std::cout << "  读取完成，当前 " << mgr.size() << " 人\n";
                break;

            case 0:
                std::cout << "  再见\n";
                return 0;

            default:
                std::cout << "  无效选项\n";
            }
        } catch (const std::exception& e) {   // 接住上面各种操作抛出的异常
            std::cout << "  操作失败: " << e.what() << "\n";
        }
    }
}
