// ============================================================
// 01_algorithm.cpp —— 常用算法实战：排序、查找、变换、求和、判断
// ============================================================
#include <iostream>   // 输入输出工具箱
#include <vector>     // 动态数组
#include <algorithm>  // 算法工具箱：sort / find / transform 等都在这里
#include <numeric>    // 数值工具箱：accumulate 在这里
#include <string>     // 字符串

struct Person {   // 一个「人」的信息：名字、年龄、分数
    std::string name;
    int age;
    double score;
};

int main()
{
    std::vector<int> v{5, 2, 8, 1, 9, 3, 7, 4, 6};

    // 小工具：先打印标签，再把整个数组打印出来
    auto show = [](const char* tag, const std::vector<int>& x) {
        std::cout << tag;
        for (int i : x) std::cout << i << " ";
        std::cout << "\n";
    };
    show("原始: ", v);   // 先把原始数组打印出来看看

    // ---------- 1. 排序 ----------
    std::sort(v.begin(), v.end());   // 默认从小到大排
    show("升序: ", v);

    std::sort(v.begin(), v.end(), std::greater<int>());   // 加上「大在前」规则，变成降序
    show("降序: ", v);

    // 自定义排序规则：奇数排前面；同为奇数或同为偶数时，按从小到大排
    // （a % 2 是求除以 2 的余数：奇数余 1，偶数余 0）
    std::sort(v.begin(), v.end(), [](int a, int b) {
        return (a % 2) > (b % 2) || (a % 2 == b % 2 && a < b);   // 奇数在前，各自升序
    });
    show("奇数优先: ", v);

    // ---------- 2. nth_element：O(n) 时间找出第 k 小的数 ----------
    std::vector<int> w{9, 1, 8, 2, 7, 3, 6, 4, 5};
    // 把第 5 小的数放到正确位置：它左边的都比它小，右边的都比它大
    std::nth_element(w.begin(), w.begin() + 4, w.end());   // 第 5 小放到下标 4 的位置
    std::cout << "\n第 5 小的元素 = " << w[4] << "\n";   // 下标从 0 开始，第 5 小在 w[4]

    // ---------- 3. 查找 ----------
    auto it = std::find(v.begin(), v.end(), 7);   // 在 v 里找数字 7
    // find 返回的是位置；如果等于 end() 就说明没找到
    std::cout << "find(7) " << (it != v.end() ? "找到" : "没找到") << "\n";

    // 找第一个满足条件的元素
    auto it2 = std::find_if(v.begin(), v.end(), [](int x) { return x > 5; });
    if (it2 != v.end()) std::cout << "第一个 >5 的 = " << *it2 << "\n";   // *it2 取出找到的值

    // binary_search 只能用在排好序的数组上，只回答「有没有」；想知道位置就用 lower_bound
    std::vector<int> sorted{1, 3, 5, 7, 9};
    std::cout << "binary_search(sorted, 7) = " << std::binary_search(sorted.begin(), sorted.end(), 7) << "\n";
    auto lb = std::lower_bound(sorted.begin(), sorted.end(), 6);   // 找第一个 >= 6 的位置
    std::cout << "lower_bound(6) 指向 " << (lb != sorted.end() ? std::to_string(*lb) : "末尾") << "\n";

    // ---------- 4. 计数与判断 ----------
    // count_if 数有几个满足条件的；all_of 检查是否全部满足；any_of 检查是否至少一个满足
    std::cout << "\ncount(>5) = " << std::count_if(v.begin(), v.end(), [](int x) { return x > 5; }) << "\n";
    std::cout << "all_of(>0) = " << std::all_of(v.begin(), v.end(), [](int x) { return x > 0; }) << "\n";
    std::cout << "any_of(>8) = " << std::any_of(v.begin(), v.end(), [](int x) { return x > 8; }) << "\n";

    // ---------- 5. transform：把每个元素按规则变成另一个值 ----------
    std::vector<int> sq(v.size());   // 造一个和 v 一样大的数组，用来装结果
    // 把 v 里的每个数平方，结果依次写进 sq
    std::transform(v.begin(), v.end(), sq.begin(), [](int x) { return x * x; });
    show("\n平方: ", sq);

    // ---------- 6. 聚合：把整个数组算成一个结果 ----------
    // accumulate 从初始值 0 开始，把每个数依次累加起来
    std::cout << "sum = " << std::accumulate(v.begin(), v.end(), 0) << "\n";
    // 连乘：初始值写 1（写 0 结果就永远是 0）；multiplies 表示「把两个数相乘」
    std::cout << "乘积 = " << std::accumulate(v.begin(), v.end(), 1, std::multiplies<int>()) << "\n";
    // max_element 返回的是指向最大值的位置，前面加 * 才是最大值本身
    std::cout << "最大 = " << *std::max_element(v.begin(), v.end()) << "\n";

    // ---------- 7. 去重：必须先把数组排好序，让相同的数挨在一起 ----------
    std::vector<int> dup{3, 1, 3, 2, 1, 5, 2};
    std::sort(dup.begin(), dup.end());   // 先排序
    // unique 把相邻的重复项挪到后面，返回新的末尾；再用 erase 把后半段删掉
    dup.erase(std::unique(dup.begin(), dup.end()), dup.end());
    show("\n去重后: ", dup);

    // ---------- 8. 给结构体排序：自己定多个字段的先后规则 ----------
    std::vector<Person> people{
        {"张三", 25, 88.5}, {"李四", 23, 92.0}, {"王五", 25, 91.0}, {"赵六", 22, 88.5}};

    // 依次比较：先比分数（高在前），分数相同比年龄（小在前），还相同比名字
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
