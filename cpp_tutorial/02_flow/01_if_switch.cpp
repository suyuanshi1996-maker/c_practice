// ============================================================
// 01_if_switch.cpp —— 分支：if / else if / switch / 查表法
// ============================================================
#include <iostream>
#include <string>
#include <array>

// 业务规则：把分数转成等级
// 反面教材是写一长串 if-else，正面是"查表 + 边界查找"，一眼能看出规则
char grade_by_if(int score)
{
    if (score < 0 || score > 100) return '?';      // 先处理非法输入，这叫"卫语句"
    if (score >= 90) return 'A';
    if (score >= 80) return 'B';
    if (score >= 70) return 'C';
    if (score >= 60) return 'D';
    return 'F';
}

// switch 版：适合"枚举/离散值 → 行为"的映射
std::string day_type(int weekday)   // 1=周一 ... 7=周日
{
    switch (weekday) {
    case 1: case 2: case 3: case 4: case 5:
        return "工作日";
    case 6: case 7:
        return "周末";
    default:
        return "非法输入";
    }
}

int main()
{
    std::cout << "=== if 链 ===\n";
    for (int s : {95, 85, 75, 65, 30, -5})
        std::cout << "分数 " << s << " → 等级 " << grade_by_if(s) << "\n";

    std::cout << "\n=== switch ===\n";
    for (int d = 0; d <= 8; ++d)
        std::cout << "第 " << d << " 天 → " << day_type(d) << "\n";

    // ---- 故意漏 break 的"贯穿"，有时候能少写代码，但必须注释 ----
    std::cout << "\n=== 贯穿（fallthrough）===\n";
    int level = 2;
    switch (level) {
    case 3:
        std::cout << "  解锁高级功能\n";
        [[fallthrough]];              // C++17 起用这个属性明确告诉编译器"我是故意的"
    case 2:
        std::cout << "  解锁中级功能\n";
        [[fallthrough]];
    case 1:
        std::cout << "  解锁基础功能\n";
        break;
    default:
        break;
    }

    // ---- 查表法：规则变成数据，改规则不用改逻辑 ----
    std::cout << "\n=== 查表法 ===\n";
    constexpr std::array<const char*, 5> kNames{"零", "一", "二", "三", "四"};
    for (int i = 0; i < 5; ++i)
        std::cout << i << " → " << kNames[i] << "\n";

    // ---- 三目与 if constexpr 预告：编译期分支见 09/14 章 ----
    int a = 7, b = 3;
    int mx = (a > b) ? a : b;
    std::cout << "\nmax(" << a << "," << b << ") = " << mx << "\n";
    return 0;
}