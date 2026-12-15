// ============================================================
// 03_recursion.cpp —— 递归（函数自己调用自己）：阶乘、斐波那契、汉诺塔
// ============================================================
#include <iostream>
#include <vector>
#include <string>

// ---- 1. 简单递归：阶乘 n! = n × (n-1) × ... × 1 ----
unsigned long long factorial(unsigned n)
{
    if (n <= 1) return 1;                  // 终止条件：到 1 就停，不再往下调
    return n * factorial(n - 1);           // 自己调用自己，每次把 n 减 1，慢慢靠近终点
}

// ---- 2. 最笨的斐波那契：重复算很多遍，O(2^n)，n=40 就要好几秒，当反面教材 ----
unsigned long long fib_naive(unsigned n)
{
    if (n < 2) return n;                           // 前两项直接返回
    return fib_naive(n - 1) + fib_naive(n - 2);    // 每一项等于前两项之和
}

// ---- 3. 记忆化：把算过的答案记下来，复杂度立刻降到 O(n) ----
unsigned long long fib_memo(unsigned n, std::vector<unsigned long long>& memo)
{
    if (n < 2) return n;
    if (memo[n] != 0) return memo[n];      // 之前算过，直接拿出来用
    return memo[n] = fib_memo(n - 1, memo) + fib_memo(n - 2, memo);   // 算完记到缓存里
}

// ---- 4. 汉诺塔：递归思路清楚，比抠性能更重要 ----
void hanoi(int n, char from, char aux, char to, int& steps)
{
    if (n == 0) return;                           // 没有盘子要挪，直接结束
    hanoi(n - 1, from, to, aux, steps);           // 把上面 n-1 个先挪到中转柱子
    ++steps;                                      // 挪最大的那个盘子，步数加 1
    hanoi(n - 1, aux, from, to, steps);           // 再把那 n-1 个盘子挪到目标柱子
}

// ---- 5. 尾递归（把累加结果作为参数往下传；注意 C++ 不保证自动优化）----
unsigned long long fact_tail(unsigned n, unsigned long long acc = 1)
{
    if (n <= 1) return acc;                // 到头了，返回累乘的结果
    return fact_tail(n - 1, acc * n);      // 把当前的乘积传下去，最后一步不用再等结果
}

int main()
{
    std::cout << "=== 阶乘 ===\n";
    for (unsigned i = 0; i <= 10; i += 5)   // 分别算 0!、5!、10!
        std::cout << i << "! = " << factorial(i) << "\n";

    std::cout << "\n=== 斐波那契：朴素 vs 记忆化 ===\n";
    std::cout << "fib_naive(30) = " << fib_naive(30) << "（已经要算几十万次）\n";

    std::vector<unsigned long long> memo(100, 0);   // 缓存数组，0 表示还没算过
    std::cout << "fib_memo(90)  = " << fib_memo(90, memo) << "（瞬间出结果）\n";

    std::cout << "\n=== 汉诺塔 5 层 ===\n";
    int steps = 0;                         // 记录一共挪了多少步
    hanoi(5, 'A', 'B', 'C', steps);        // 5 个盘子，从 A 柱经 B 柱挪到 C 柱
    std::cout << "最少需要 " << steps << " 步（公式 2^n-1）\n";

    std::cout << "\n=== 尾递归写法 ===\n";
    std::cout << "fact_tail(20) = " << fact_tail(20) << "\n";

    std::cout << "\n=== 爆栈说明 ===\n";
    std::cout << "Linux 默认栈 8MB，每层递归约占几十到几百字节，\n"
              << "深度上万就有风险。真要递归几百万层，得改用显式栈（std::vector 当栈用）。\n";
    return 0;
}
