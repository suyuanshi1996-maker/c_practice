// ============================================================
// 01_algorithm.cpp —— 排序、查找、变换、聚合、判断的实战
// ============================================================
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>
#include <string>

struct Person {
    std::string name;
    int age;
    double score;
};

int main()
{
    std::vector<int> v{5, 2, 8, 1, 9, 3, 7, 4, 6};

    auto show = [](const char* tag, const std::vector<int>& x) {
        std::cout << tag;
        for (int i : x) std::cout << i << " ";
        std::cout << "\n";
    };
    show("原始: ", v);

    // ---------- 1. 排序 ----------
    std::sort(v.begin(), v.end());                       // 升序
    show("升序: ", v);

    std::sort(v.begin(), v.end(), std::greater<int>());   // 降序
    show("降序: ", v);

    std::sort(v.begin(), v.end(), [](int a, int b) {
        return (a % 2) > (b % 2) || (a % 2 == b % 2 && a < b);   // 奇数在前，各自升序
    });
    show("奇数优先: ", v);

    // ---------- 2. nth_element：O(n) 求第 k 小 ----------
    std::vector<int> w{9, 1, 8, 2, 7, 3, 6, 4, 5};
    std::nth_element(w.begin(), w.begin() + 4, w.end());   // 第 5 小放到下标 4
    std::cout << "\n第 5 小的元素 = " << w[4] << "\n";

    // ---------- 3. 查找 ----------
    auto it = std::find(v.begin(), v.end(), 7);
    std::cout << "find(7) " << (it != v.end() ? "找到" : "没找到") << "\n";

    auto it2 = std::find_if(v.begin(), v.end(), [](int x) { return x > 5; });
    if (it2 != v.end()) std::cout << "第一个 >5 的 = " << *it2 << "\n";

    // binary_search 要求先排序，返回 bool；要位置用 lower_bound
    std::vector<int> sorted{1, 3, 5, 7, 9};
    std::cout << "binary_search(sorted, 7) = " << std::binary_search(sorted.begin(), sorted.end(), 7) << "\n";
    auto lb = std::lower_bound(sorted.begin(), sorted.end(), 6);
    std::cout << "lower_bound(6) 指向 " << (lb != sorted.end() ? std::to_string(*lb) : "末尾") << "\n";

    // ---------- 4. 计数与判断 ----------
    std::cout << "\ncount(>5) = " << std::count_if(v.begin(), v.end(), [](int x) { return x > 5; }) << "\n";
    std::cout << "all_of(>0) = " << std::all_of(v.begin(), v.end(), [](int x) { return x > 0; }) << "\n";
    std::cout << "any_of(>8) = " << std::any_of(v.begin(), v.end(), [](int x) { return x > 8; }) << "\n";

    // ---------- 5. transform：映射 ----------
    std::vector<int> sq(v.size());
    std::transform(v.begin(), v.end(), sq.begin(), [](int x) { return x * x; });
    show("\n平方: ", sq);

    // ---------- 6. 聚合 ----------
    std::cout << "sum = " << std::accumulate(v.begin(), v.end(), 0) << "\n";
    std::cout << "乘积 = " << std::accumulate(v.begin(), v.end(), 1, std::multiplies<int>()) << "\n";
    std::cout << "最大 = " << *std::max_element(v.begin(), v.end()) << "\n";

    // ---------- 7. 去重（先排序）----------
    std::vector<int> dup{3, 1, 3, 2, 1, 5, 2};
    std::sort(dup.begin(), dup.end());
    dup.erase(std::unique(dup.begin(), dup.end()), dup.end());
    show("\n去重后: ", dup);

    // ---------- 8. 对结构体排序：按多个字段 ----------
    std::vector<Person> people{
        {"张三", 25, 88.5}, {"李四", 23, 92.0}, {"王五", 25, 91.0}, {"赵六", 22, 88.5}};

    std::sort(people.begin(), people.end(), [](const Person& a, const Person& b) {
        if (a.score != b.score) return a.score > b.score;   // 分数高的在前
        if (a.age   != b.age)   return a.age < b.age;        // 年龄小的在前
        return a.name < b.name;                              // 名字字典序
    });

    std::cout << "\n按 分数↓ 年龄↑ 名字↑ 排序:\n";
    for (const auto& p : people)
        std::cout << "  " << p.name << "  " << p.age << " 岁  " << p.score << " 分\n";
    return 0;
}