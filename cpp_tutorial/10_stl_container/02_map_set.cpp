// ============================================================
// 02_map_set.cpp —— map/unordered_map 的查找、插入、删除与陷阱
// ============================================================
#include <iostream>
#include <map>
#include <unordered_map>
#include <set>
#include <string>
#include <vector>

int main()
{
    // ---------- 1. map：有序，按 key 排序遍历 ----------
    std::map<std::string, int> scores;
    scores["张三"] = 90;                 // operator[] 不存在就插入默认值
    scores["李四"] = 85;
    scores.insert({"王五", 78});          // 已存在则插入失败
    scores.emplace("赵六", 95);           // 原地构造，效率略高

    std::cout << "=== map（按 key 字典序）===\n";
    for (const auto& [name, score] : scores)
        std::cout << "  " << name << " : " << score << "\n";

    // ---------- 2. operator[] 的坑：查不到会插入默认值 ----------
    std::cout << "\n=== operator[] 的陷阱 ===\n";
    std::cout << "查询前 size = " << scores.size() << "\n";
    std::cout << "scores[\"不存在\"] = " << scores["不存在"] << "（返回 0）\n";
    std::cout << "查询后 size = " << scores.size() << "（被偷偷插入了！）\n";

    // 正确做法
    auto it = scores.find("张三");
    if (it != scores.end())
        std::cout << "find 找到 张三 = " << it->second << "\n";

    if (scores.contains("李四"))                 // C++20
        std::cout << "contains 判断 李四 存在\n";

    try {
        std::cout << "at(\"王五\") = " << scores.at("王五") << "\n";
        scores.at("没有这个人");                  // at 找不到会抛异常
    } catch (const std::out_of_range&) {
        std::cout << "at 找不到时抛 out_of_range\n";
    }

    // ---------- 3. 遍历中删除：用迭代器，别用范围 for ----------
    std::cout << "\n=== 遍历中删除不及格的 ===\n";
    for (auto it2 = scores.begin(); it2 != scores.end(); ) {
        if (it2->second < 80) it2 = scores.erase(it2);
        else ++it2;
    }
    for (const auto& [name, score] : scores)
        std::cout << "  剩下 " << name << " : " << score << "\n";

    // ---------- 4. unordered_map：无序但查找平均 O(1) ----------
    std::unordered_map<std::string, int> counter;
    std::vector<std::string> words{"apple", "banana", "apple", "cherry", "banana", "apple"};
    for (const auto& w : words) ++counter[w];

    std::cout << "\n=== unordered_map 词频（顺序不固定）===\n";
    for (const auto& [w, c] : counter)
        std::cout << "  " << w << " 出现 " << c << " 次\n";
    std::cout << "bucket_count = " << counter.bucket_count() << "\n";

    // ---------- 5. set：去重 + 有序 ----------
    std::set<int> s{5, 1, 3, 1, 5, 9};
    std::cout << "\n=== set 自动去重排序 ===\n  内容: ";
    for (int x : s) std::cout << x << " ";
    std::cout << "（大小 " << s.size() << "）\n";

    s.insert(7);
    std::cout << "插入 7 后: ";
    for (int x : s) std::cout << x << " ";
    std::cout << "\n";

    // 找第一个 >= 4 的元素
    auto lb = s.lower_bound(4);
    if (lb != s.end()) std::cout << "lower_bound(4) = " << *lb << "\n";

    // ---------- 6. 自定义类型做 key ----------
    struct Point { int x, y; };
    // map 需要 operator<（或用比较器）
    auto cmp = [](const Point& a, const Point& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    };
    std::map<Point, std::string, decltype(cmp)> pmap(cmp);
    pmap[{1, 2}] = "点A";
    pmap[{3, 4}] = "点B";
    std::cout << "\n自定义 key 的 map 大小 = " << pmap.size()
              << "，查 {1,2} → " << pmap[{1, 2}] << "\n";
    return 0;
}