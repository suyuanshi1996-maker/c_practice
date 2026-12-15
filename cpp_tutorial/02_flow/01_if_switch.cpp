// ============================================================
// 01_if_switch.cpp —— 做选择：if / else if / switch / 查表法
// ============================================================
#include <iostream>
#include <string>
#include <array>

// 需求：把考试分数转成等级
// 反面教材是一长串 if-else；更好的做法是「查表 + 找边界」，规则一眼能看懂
char grade_by_if(int score)
{
    if (score < 0 || score > 100) return '?';      // 先把不合法的分数挡掉，这种写法叫「卫语句」
    if (score >= 90) return 'A';                   // 90 分以上是 A
    if (score >= 80) return 'B';                   // 下面的判断同理，因为前面的都没命中
    if (score >= 70) return 'C';
    if (score >= 60) return 'D';
    return 'F';                                    // 剩下的都是不及格
}

// switch 版：适合「从几个固定选项里选一个」的情况
std::string day_type(int weekday)   // 参数：1=周一 ... 7=周日
{
    switch (weekday) {
    case 1: case 2: case 3: case 4: case 5:   // 周一到周五都是工作日
        return "工作日";
    case 6: case 7:                            // 周六、周日是周末
        return "周末";
    default:                                   // 其它数字就是乱填的
        return "非法输入";
    }
}

int main()
{
    std::cout << "=== if 链 ===\n";
    for (int s : {95, 85, 75, 65, 30, -5})   // 挨个拿这些分数去试
        std::cout << "分数 " << s << " → 等级 " << grade_by_if(s) << "\n";

    std::cout << "\n=== switch ===\n";
    for (int d = 0; d <= 8; ++d)   // 0 到 8 都试一遍，包括非法输入
        std::cout << "第 " << d << " 天 → " << day_type(d) << "\n";

    // ---- 故意不写 break 叫「贯穿」：会继续执行下一个分支，偶尔能省代码，但一定要写注释 ----
    std::cout << "\n=== 贯穿（fallthrough）===\n";
    int level = 2;   // 假设当前等级是 2
    switch (level) {
    case 3:
        std::cout << "  解锁高级功能\n";
        [[fallthrough]];              // C++17 起用这个标记告诉编译器「我是故意不 break 的」
    case 2:
        std::cout << "  解锁中级功能\n";
        [[fallthrough]];              // 同上：故意继续往下走
    case 1:
        std::cout << "  解锁基础功能\n";
        break;                        // 这次真的结束 switch
    default:
        break;
    }

    // ---- 查表法：把规则放进表里当数据，以后改规则不用改代码逻辑 ----
    std::cout << "\n=== 查表法 ===\n";
    constexpr std::array<const char*, 5> kNames{"零", "一", "二", "三", "四"};   // 下标直接对应文字
    for (int i = 0; i < 5; ++i)
        std::cout << i << " → " << kNames[i] << "\n";   // 用数字当下标查表

    // ---- 三目运算符（条件 ? 值1 : 值2）先预热一下，编译期分支见 09/14 章 ----
    int a = 7, b = 3;
    int mx = (a > b) ? a : b;      // 条件成立就取 a，否则取 b，等价于求较大值
    std::cout << "\nmax(" << a << "," << b << ") = " << mx << "\n";
    return 0;
}
