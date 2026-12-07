// ============================================================
// student.cpp —— 学生成绩管理的全部实现
// ============================================================
#include "student.h"

#include <algorithm>
#include <fstream>
#include <numeric>
#include <sstream>
#include <stdexcept>

namespace school {

// ---------- Student ----------
double Student::total() const
{
    return std::accumulate(scores.begin(), scores.end(), 0.0);
}

double Student::average() const
{
    return scores.empty() ? 0.0 : total() / static_cast<double>(scores.size());
}

bool Student::passed(double pass_line) const
{
    // 任何一科不及格就算没通过
    return std::all_of(scores.begin(), scores.end(),
                       [pass_line](double s) { return s >= pass_line; });
}

// ---------- 增删改查 ----------
void StudentManager::add(const Student& s)
{
    if (s.id <= 0) throw std::invalid_argument("学号必须为正整数");
    if (s.name.empty()) throw std::invalid_argument("姓名不能为空");
    if (s.scores.empty()) throw std::invalid_argument("至少要有一科成绩");
    if (students_.count(s.id)) throw std::invalid_argument("学号已存在: " + std::to_string(s.id));
    students_[s.id] = s;
}

bool StudentManager::remove(int id)
{
    return students_.erase(id) > 0;
}

const Student* StudentManager::find(int id) const
{
    auto it = students_.find(id);
    return it == students_.end() ? nullptr : &it->second;
}

std::vector<Student> StudentManager::find_by_name(const std::string& keyword) const
{
    std::vector<Student> hits;
    for (const auto& [id, s] : students_)
        if (s.name.find(keyword) != std::string::npos) hits.push_back(s);
    return hits;
}

void StudentManager::update(const Student& s)
{
    auto it = students_.find(s.id);
    if (it == students_.end()) throw std::invalid_argument("学号不存在: " + std::to_string(s.id));
    if (s.scores.empty()) throw std::invalid_argument("至少要有一科成绩");
    it->second = s;
}

// ---------- 排序：只排学号列表，不动数据 ----------
std::vector<int> StudentManager::rank_by_total() const
{
    std::vector<int> ids;
    ids.reserve(students_.size());
    for (const auto& kv : students_) ids.push_back(kv.first);

    std::sort(ids.begin(), ids.end(), [this](int a, int b) {
        const Student& sa = students_.at(a);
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
        if (subject_index < kv.second.scores.size()) ids.push_back(kv.first);

    std::sort(ids.begin(), ids.end(), [this, subject_index](int a, int b) {
        return students_.at(a).scores[subject_index] > students_.at(b).scores[subject_index];
    });
    return ids;
}

// ---------- 统计 ----------
StudentManager::Stats StudentManager::stats() const
{
    Stats st;
    st.count = students_.size();
    if (students_.empty()) return st;

    double sum = 0.0;
    std::size_t pass_cnt = 0;
    for (const auto& [id, s] : students_) {
        sum += s.total();
        st.highest_total = std::max(st.highest_total, s.total());
        if (s.passed()) ++pass_cnt;
    }
    st.average_total = sum / static_cast<double>(students_.size());
    st.pass_rate = static_cast<double>(pass_cnt) / static_cast<double>(students_.size());
    return st;
}

// ---------- 持久化 ----------
void StudentManager::save_csv(const std::string& path) const
{
    std::ofstream out(path);
    if (!out) throw std::runtime_error("无法写入文件: " + path);

    out << "id,name,scores\n";
    for (const auto& [id, s] : students_) {
        out << s.id << "," << s.name << ",";
        for (std::size_t i = 0; i < s.scores.size(); ++i) {
            if (i) out << "|";
            out << s.scores[i];
        }
        out << "\n";
    }
}

void StudentManager::load_csv(const std::string& path)
{
    std::ifstream in(path);
    if (!in) throw std::runtime_error("无法打开文件: " + path);

    std::string line;
    std::getline(in, line);                 // 跳过表头
    int line_no = 1;

    while (std::getline(in, line)) {
        ++line_no;
        if (line.empty()) continue;

        std::istringstream ls(line);
        std::string id_s, name, scores_s;
        if (!std::getline(ls, id_s, ',') || !std::getline(ls, name, ',') || !std::getline(ls, scores_s)) {
            throw std::runtime_error("第 " + std::to_string(line_no) + " 行格式错误");
        }

        Student s;
        s.id = std::stoi(id_s);             // 非法数字会抛 invalid_argument
        s.name = name;
        std::istringstream ss(scores_s);
        std::string item;
        while (std::getline(ss, item, '|'))
            s.scores.push_back(std::stod(item));

        students_[s.id] = s;                // 直接覆盖，重复学号以最后一行为准
    }
}

}  // namespace school