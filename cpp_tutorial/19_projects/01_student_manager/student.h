// ============================================================
// student.h —— 学生成绩管理系统：数据结构和对外接口（只写声明）
// 构建：cmake -S . -B build && cmake --build build -j && ./build/student_manager
// ============================================================
#pragma once   // 防止这个头文件被同一个 .cpp 重复包含

#include <map>      // 键值对容器，用来按学号存学生
#include <string>   // 字符串
#include <vector>   // 可变长数组

namespace school {   // 用命名空间把本项目的代码包起来，避免和别人重名

// ---------- 单个学生 ----------
struct Student {
    int id = 0;                     // 学号，唯一
    std::string name;               // 姓名
    std::vector<double> scores;     // 各科成绩，每个分数都是小数

    double total() const;           // 算总分
    double average() const;         // 算平均分
    bool passed(double pass_line = 60.0) const;   // 是否全部及格，默认及格线 60 分
};

// ---------- 管理器：只管数据，不管输入输出 ----------
class StudentManager {
public:
    // 增：学号已存在则抛 std::invalid_argument（异常：参数不合法）
    void add(const Student& s);
    // 删：返回是否真的删掉了
    bool remove(int id);
    // 查：按学号找，找不到返回 nullptr（空指针）
    const Student* find(int id) const;
    // 按姓名模糊查找：名字里包含关键词的都算命中
    std::vector<Student> find_by_name(const std::string& keyword) const;
    // 改：整条替换，学号必须存在
    void update(const Student& s);

    // 排序：返回按总分从高到低的学号列表，不改原容器
    std::vector<int> rank_by_total() const;
    // 排序：按指定科目（下标从 0 开始）从高到低
    std::vector<int> rank_by_subject(std::size_t subject_index) const;

    // 统计
    struct Stats {
        std::size_t count = 0;          // 学生人数
        double average_total = 0.0;     // 平均总分
        double highest_total = 0.0;     // 最高总分
        double pass_rate = 0.0;         // 通过率，0.0 ~ 1.0（乘 100 就是百分比）
    };
    Stats stats() const;   // 算出上面这些统计数据

    // 存到文件 / 从文件读取（CSV：逗号分隔的文本表格，一行一个学生）
    void save_csv(const std::string& path) const;
    void load_csv(const std::string& path);

    std::size_t size() const { return students_.size(); }              // 当前有多少学生
    const std::map<int, Student>& all() const { return students_; }    // 拿到全部学生（只读）

private:
    std::map<int, Student> students_;   // 学号 → 学生，key 唯一，天然不会重复
};

}  // namespace school
