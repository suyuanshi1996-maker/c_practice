// ============================================================
// 02_map_set.cpp —— map / unordered_map 怎么查、加、删，以及几个常见的坑
// ============================================================
#include <iostream>        // 输入输出工具箱
#include <map>             // 有序字典 map
#include <unordered_map>   // 无序字典 unordered_map
#include <set>             // 自带去重和排序的集合
#include <string>          // 字符串
#include <vector>          // 动态数组

int main()
{
    // ---------- 1. map：会自动按 key（键）从小到大排好序 ----------
    std::map<std::string, int> scores;   // 一个「名字 → 分数」的字典
    scores["张三"] = 90;   // 用 [] 赋值：查不到会先建一条默认 0 的记录，再改成 90
    scores["李四"] = 85;
    scores.insert({"王五", 78});   // insert：这个名字已存在就插不进去（不会覆盖）
    scores.emplace("赵六", 95);   // emplace：直接在字典里造一条记录，比 insert 少一步拷贝

    std::cout << "=== map（按 key 字典序）===\n";
    for (const auto& [name, score] : scores)   // 一次把名字和分数都取出来
        std::cout << "  " << name << " : " << score << "\n";

    // ---------- 2. operator[] 的坑：查不到会偷偷插一条新记录 ----------
    std::cout << "\n=== operator[] 的陷阱 ===\n";
    std::cout << "查询前 size = " << scores.size() << "\n";
    std::cout << "scores[\"不存在\"] = " << scores["不存在"] << "（返回 0）\n";
    std::cout << "查询后 size = " << scores.size() << "（被偷偷插入了！）\n";

    // 正确做法：只想查、不想改字典，就用 find / contains / at
    auto it = scores.find("张三");   // find 返回指向这条记录的位置，找不到就返回 end()
    if (it != scores.end())   // 不等于 end() 说明找到了
        std::cout << "find 找到 张三 = " << it->second << "\n";   // it->second 就是分数

    if (scores.contains("李四"))   // contains 只回答「在不在」，C++20 新增
        std::cout << "contains 判断 李四 存在\n";

    try {
        std::cout << "at(\"王五\") = " << scores.at("王五") << "\n";
        scores.at("没有这个人");   // at 找不到会直接抛异常
    } catch (const std::out_of_range&) {   // 接住「超出范围」异常，类型后面不写变量名也行
        std::cout << "at 找不到时抛 out_of_range\n";
    }

    // ---------- 3. 边遍历边删：要用迭代器，不能用范围 for ----------
    std::cout << "\n=== 遍历中删除不及格的 ===\n";
    for (auto it2 = scores.begin(); it2 != scores.end(); ) {   // ++ 放在循环体里
        if (it2->second < 80) it2 = scores.erase(it2);   // 低于 80 分就删掉，并接上下一个位置
        else ++it2;   // 及格就正常往后走
    }
    for (const auto& [name, score] : scores)   // 范围 for 里不能删元素，这里只负责打印
        std::cout << "  剩下 " << name << " : " << score << "\n";

    // ---------- 4. unordered_map：不排序，但查找平均 O(1)（几乎不花时间） ----------
    std::unordered_map<std::string, int> counter;   // 用来数每个单词出现几次
    std::vector<std::string> words{"apple", "banana", "apple", "cherry", "banana", "apple"};
    for (const auto& w : words) ++counter[w];   // 每出现一次就加 1，没见过会自动新建

    std::cout << "\n=== unordered_map 词频（顺序不固定）===\n";
    for (const auto& [w, c] : counter)
        std::cout << "  " << w << " 出现 " << c << " 次\n";
    std::cout << "bucket_count = " << counter.bucket_count() << "\n";   // 内部「桶」的数量

    // ---------- 5. set：自动去重 + 自动从小到大排好序 ----------
    std::set<int> s{5, 1, 3, 1, 5, 9};   // 重复的 1 和 5 会被自动去掉
    std::cout << "\n=== set 自动去重排序 ===\n  内容: ";
    for (int x : s) std::cout << x << " ";
    std::cout << "（大小 " << s.size() << "）\n";

    s.insert(7);   // 插入 7，set 会自动把它放到合适的位置保持有序
    std::cout << "插入 7 后: ";
    for (int x : s) std::cout << x << " ";
    std::cout << "\n";

    // lower_bound(4)：找第一个「大于等于 4」的元素
    auto lb = s.lower_bound(4);
    // 迭代器像「指向元素的位置标记」，前面加 * 就是取出那个元素的值
    if (lb != s.end()) std::cout << "lower_bound(4) = " << *lb << "\n";

    // ---------- 6. 用自定义类型（结构体）当 key ----------
    struct Point { int x, y; };   // 一个只有两个整数坐标的点
    // map 内部要按顺序排，所以得告诉它两个 Point 怎么比大小
    // 比较规则：先比 x，x 一样再比 y
    auto cmp = [](const Point& a, const Point& b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    };
    std::map<Point, std::string, decltype(cmp)> pmap(cmp);   // 把比较规则 cmp 交给 map
    pmap[{1, 2}] = "点A";
    pmap[{3, 4}] = "点B";
    std::cout << "\n自定义 key 的 map 大小 = " << pmap.size()
              << "，查 {1,2} → " << pmap[{1, 2}] << "\n";
    return 0;
}
