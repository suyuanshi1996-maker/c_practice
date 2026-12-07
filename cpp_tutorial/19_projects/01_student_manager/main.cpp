// ============================================================
// main.cpp —— 命令行菜单（只负责输入输出，业务逻辑全在 StudentManager）
// ============================================================
#include "student.h"

#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

using school::Student;
using school::StudentManager;

// ---------- 输入辅助：读一行再解析，避免 cin 坏掉 ----------
int read_int(const std::string& prompt)
{
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return -1;
        try { return std::stoi(line); }
        catch (...) { std::cout << "  请输入合法整数\n"; }
    }
}

double read_double(const std::string& prompt)
{
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return 0.0;
        try { return std::stod(line); }
        catch (...) { std::cout << "  请输入合法数字\n"; }
    }
}

void print_student(const Student& s)
{
    std::cout << "  " << std::setw(6) << s.id << "  " << std::setw(10) << s.name << "  成绩: ";
    for (double x : s.scores) std::cout << std::fixed << std::setprecision(1) << x << " ";
    std::cout << " 总分 " << s.total() << " 均分 " << std::setprecision(2) << s.average()
              << (s.passed() ? "  通过" : "  未通过") << "\n";
}

void print_ranking(const StudentManager& mgr, const std::vector<int>& ids, const std::string& title)
{
    std::cout << "\n  【" << title << "】\n";
    int rank = 1;
    for (int id : ids) {
        const Student* s = mgr.find(id);
        if (!s) continue;
        std::cout << "  第 " << rank++ << " 名: ";
        print_student(*s);
    }
    if (ids.empty()) std::cout << "  （无数据）\n";
}

int main()
{
    StudentManager mgr;

    // 预置几条数据，方便直接看效果
    try {
        mgr.add({1001, "张三", {92, 85, 78}});
        mgr.add({1002, "李四", {66, 72, 59}});
        mgr.add({1003, "王五", {88, 91, 95}});
        mgr.add({1004, "赵六", {55, 60, 61}});
    } catch (const std::exception& e) {
        std::cerr << "初始化数据失败: " << e.what() << "\n";
    }

    std::cout << "===== 学生成绩管理系统 =====\n";
    std::cout << "已预置 4 条数据。\n";

    while (true) {
        std::cout << "\n1) 列出全部  2) 添加  3) 删除  4) 按学号查  5) 按姓名查\n"
                  << "6) 总分排名  7) 单科排名  8) 统计  9) 保存 CSV  10) 读取 CSV  0) 退出\n";
        int choice = read_int("请选择: ");

        try {
            switch (choice) {
            case 1:
                std::cout << "\n  【全部学生】共 " << mgr.size() << " 人\n";
                for (const auto& [id, s] : mgr.all()) print_student(s);
                break;

            case 2: {
                Student s;
                s.id = read_int("  学号: ");
                std::cout << "  姓名: ";
                std::getline(std::cin, s.name);
                int n = read_int("  科目数: ");
                for (int i = 0; i < n; ++i)
                    s.scores.push_back(read_double("  第 " + std::to_string(i + 1) + " 科成绩: "));
                mgr.add(s);
                std::cout << "  添加成功\n";
                break;
            }

            case 3: {
                int id = read_int("  要删除的学号: ");
                std::cout << (mgr.remove(id) ? "  已删除\n" : "  学号不存在\n");
                break;
            }

            case 4: {
                int id = read_int("  学号: ");
                if (const Student* s = mgr.find(id)) print_student(*s);
                else std::cout << "  没找到\n";
                break;
            }

            case 5: {
                std::cout << "  姓名关键词: ";
                std::string kw;
                std::getline(std::cin, kw);
                auto hits = mgr.find_by_name(kw);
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
                auto st = mgr.stats();
                std::cout << "\n  【统计】\n"
                          << "  人数     = " << st.count << "\n"
                          << "  平均总分 = " << std::fixed << std::setprecision(2) << st.average_total << "\n"
                          << "  最高总分 = " << st.highest_total << "\n"
                          << "  通过率   = " << st.pass_rate * 100 << "%\n";
                break;
            }

            case 9:
                mgr.save_csv("students.csv");
                std::cout << "  已保存到 students.csv\n";
                break;

            case 10:
                mgr.load_csv("students.csv");
                std::cout << "  读取完成，当前 " << mgr.size() << " 人\n";
                break;

            case 0:
                std::cout << "  再见\n";
                return 0;

            default:
                std::cout << "  无效选项\n";
            }
        } catch (const std::exception& e) {
            std::cout << "  操作失败: " << e.what() << "\n";
        }
    }
}