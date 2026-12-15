// ============================================================
// student.cpp —— 学生成绩管理系统的具体实现
// ============================================================
#include "student.h"   // 对应的头文件，声明都在里面

#include <algorithm>   // sort、all_of 等算法
#include <fstream>     // 读写文件
#include <numeric>     // accumulate 求和
#include <sstream>     // 字符串流，把字符串当输入/输出用
#include <stdexcept>   // 标准异常类型

namespace school {

// ---------- Student：单个学生的成绩计算 ----------
double Student::total() const
{
    return std::accumulate(scores.begin(), scores.end(), 0.0);   // 从 0.0 开始把所有成绩加起来
}

double Student::average() const
{
    // 没有成绩就返回 0，避免除以 0
    return scores.empty() ? 0.0 : total() / static_cast<double>(scores.size());
}

bool Student::passed(double pass_line) const
{
    // 任何一科不及格就算没通过：检查所有成绩是否都 >= 及格线
    return std::all_of(scores.begin(), scores.end(),
                       [pass_line](double s) { return s >= pass_line; });
}

// ---------- 增删改查 ----------
void StudentManager::add(const Student& s)
{
    // 参数不合法就抛异常（invalid_argument = 参数无效），调用方用 try/catch 接住
    if (s.id <= 0) throw std::invalid_argument("学号必须为正整数");
    if (s.name.empty()) throw std::invalid_argument("姓名不能为空");
    if (s.scores.empty()) throw std::invalid_argument("至少要有一科成绩");
    if (students_.count(s.id)) throw std::invalid_argument("学号已存在: " + std::to_string(s.id));
    students_[s.id] = s;   // 以学号为 key 存进去
}

bool StudentManager::remove(int id)
{
    return students_.erase(id) > 0;   // erase 返回删掉的个数，删到了就是 true
}

const Student* StudentManager::find(int id) const
{
    auto it = students_.find(id);   // 在 map 里按学号找
    return it == students_.end() ? nullptr : &it->second;   // 没找到返回空指针，找到返回指针
}

std::vector<Student> StudentManager::find_by_name(const std::string& keyword) const
{
    std::vector<Student> hits;   // 存放所有命中的学生
    for (const auto& [id, s] : students_)   // 结构化绑定：把键值对拆成 id 和 s
        if (s.name.find(keyword) != std::string::npos) hits.push_back(s);   // 名字包含关键词
    return hits;
}

void StudentManager::update(const Student& s)
{
    auto it = students_.find(s.id);   // 先按学号找到这个学生
    if (it == students_.end()) throw std::invalid_argument("学号不存在: " + std::to_string(s.id));
    if (s.scores.empty()) throw std::invalid_argument("至少要有一科成绩");
    it->second = s;   // 用新数据整条替换旧数据
}

// ---------- 排序：只排学号列表，不动数据 ----------
std::vector<int> StudentManager::rank_by_total() const
{
    std::vector<int> ids;
    ids.reserve(students_.size());   // 预留空间，避免边加边扩容
    for (const auto& kv : students_) ids.push_back(kv.first);   // 先把所有学号收集起来

    std::sort(ids.begin(), ids.end(), [this](int a, int b) {   // 自定义比较规则
        const Student& sa = students_.at(a);   // at() 按学号取出学生
        const Student& sb = students_.at(b);
        if (sa.total() != sb.total()) return sa.total() > sb.total();   // 总分高的在前
        return sa.id < sb.id;                                            // 总分相同按学号
    });
    return ids;
}

std::vector<int> StudentManager::rank_by_subject(std::size_t subject_index) const
{
    std::vector<int> ids;
    ids.reserve(students_.size());
    for (const auto& kv : students_)
        if (subject_index < kv.second.scores.size()) ids.push_back(kv.first);   // 只排有这一科的

    // 按指定科目的分数从高到低排序
    std::sort(ids.begin(), ids.end(), [this, subject_index](int a, int b) {
        return students_.at(a).scores[subject_index] > students_.at(b).scores[subject_index];
    });
    return ids;
}

// ---------- 统计 ----------
StudentManager::Stats StudentManager::stats() const
{
    Stats st;
    st.count = students_.size();        // 总人数
    if (students_.empty()) return st;   // 没有学生就直接返回，下面省得除以 0

    double sum = 0.0;            // 所有人的总分之和
    std::size_t pass_cnt = 0;    // 全部通过的人数
    for (const auto& [id, s] : students_) {
        sum += s.total();
        st.highest_total = std::max(st.highest_total, s.total());   // 不断刷新最高分
        if (s.passed()) ++pass_cnt;
    }
    st.average_total = sum / static_cast<double>(students_.size());   // 平均总分
    // 通过率 = 全部通过的人数 / 总人数
    st.pass_rate = static_cast<double>(pass_cnt) / static_cast<double>(students_.size());
    return st;
}

// ---------- 保存到文件 / 从文件读取（CSV 文本格式） ----------
void StudentManager::save_csv(const std::string& path) const
{
    std::ofstream out(path);   // 打开文件，准备往里写
    if (!out) throw std::runtime_error("无法写入文件: " + path);   // 打不开就报错

    out << "id,name,scores\n";   // 第一行是表头（每一列叫什么）
    for (const auto& [id, s] : students_) {
        out << s.id << "," << s.name << ",";   // 学号,姓名,
        for (std::size_t i = 0; i < s.scores.size(); ++i) {
            if (i) out << "|";              // 成绩之间用 | 隔开，避免和逗号混淆
            out << s.scores[i];
        }
        out << "\n";   // 换行，一个学生占一行
    }
}

void StudentManager::load_csv(const std::string& path)
{
    std::ifstream in(path);   // 打开文件，准备读
    if (!in) throw std::runtime_error("无法打开文件: " + path);   // 打不开就报错

    std::string line;
    std::getline(in, line);                 // 先读掉第一行表头
    int line_no = 1;                        // 当前行号，报错时用来指出哪一行有问题

    while (std::getline(in, line)) {        // 一行一行往下读
        ++line_no;
        if (line.empty()) continue;         // 空行跳过

        std::istringstream ls(line);        // 把这一行当成输入流来切分
        std::string id_s, name, scores_s;
        // 按逗号切不出三段（学号、姓名、成绩），说明这一行格式不对
        if (!std::getline(ls, id_s, ',') || !std::getline(ls, name, ',') || !std::getline(ls, scores_s)) {
            throw std::runtime_error("第 " + std::to_string(line_no) + " 行格式错误");
        }

        Student s;
        s.id = std::stoi(id_s);   // 字符串转成整数；不是数字会抛 invalid_argument
        s.name = name;
        std::istringstream ss(scores_s);   // 再把成绩那一段按 | 切开
        std::string item;
        while (std::getline(ss, item, '|'))
            s.scores.push_back(std::stod(item));   // 字符串转成小数

        students_[s.id] = s;   // 直接覆盖，重复学号以最后一行为准
    }
}

}  // namespace school
