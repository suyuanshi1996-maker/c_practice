// ============================================================
// student.h —— 学生成绩管理：数据结构 + 管理器接口
// 构建：cmake -S . -B build && cmake --build build -j && ./build/student_manager
// ============================================================
#pragma once

#include <map>
#include <string>
#include <vector>

namespace school {

// ---------- 单个学生 ----------
struct Student {
    int id = 0;                     // 学号，唯一
    std::string name;
    std::vector<double> scores;     // 各科成绩

    double total() const;
    double average() const;
    bool passed(double pass_line = 60.0) const;
};

// ---------- 管理器：只管数据，不管输入输出 ----------
class StudentManager {
public:
    // 增：学号已存在则抛 std::invalid_argument
    void add(const Student& s);
    // 删：返回是否真的删掉了
    bool remove(int id);
    // 查
    const Student* find(int id) const;
    std::vector<Student> find_by_name(const std::string& keyword) const;
    // 改：整条替换，学号必须存在
    void update(const Student& s);

    // 排序：返回按总分从高到低的学号列表，不改原容器
    std::vector<int> rank_by_total() const;
    // 排序：按指定科目（下标从 0 开始）从高到低
    std::vector<int> rank_by_subject(std::size_t subject_index) const;

    // 统计
    struct Stats {
        std::size_t count = 0;
        double average_total = 0.0;
        double highest_total = 0.0;
        double pass_rate = 0.0;     // 0.0 ~ 1.0
    };
    Stats stats() const;

    // 持久化：CSV，一行一个学生
    void save_csv(const std::string& path) const;
    void load_csv(const std::string& path);

    std::size_t size() const { return students_.size(); }
    const std::map<int, Student>& all() const { return students_; }

private:
    std::map<int, Student> students_;   // 学号 → 学生，天然去重
};

}  // namespace school