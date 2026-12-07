// ============================================================
// 03_recursion.cpp —— 递归：阶乘、斐波那契、汉诺塔、爆栈演示
// ============================================================
#include <iostream>
#include <vector>
#include <string>

// ---- 1. 线性递归：阶乘 ----
unsigned long long factorial(unsigned n)
{
    if (n <= 1) return 1;                  // 终止条件
    return n * factorial(n - 1);           // 向终止条件收敛
}

// ---- 2. 朴素斐波那契：O(2^n)，n=40 就要好几秒，教学反例 ----
unsigned long long fib_naive(unsigned n)
{
    if (n < 2) return n;
    return fib_naive(n - 1) + fib_naive(n - 2);
}

// ---- 3. 记忆化：加个缓存，复杂度立刻降到 O(n) ----
unsigned long long fib_memo(unsigned n, std::vector<unsigned long long>& memo)
{
    if (n < 2) return n;
    if (memo[n] != 0) return memo[n];      // 算过就直接取
    return memo[n] = fib_memo(n - 1, memo) + fib_memo(n - 2, memo);
}

// ---- 4. 汉诺塔：递归思路清晰胜过性能 ----
void hanoi(int n, char from, char aux, char to, int& steps)
{
    if (n == 0) return;
    hanoi(n - 1, from, to, aux, steps);    // 把上面 n-1 个挪走
    ++steps;                               // 挪最大的那个
    hanoi(n - 1, aux, from, to, steps);    // 把 n-1 个挪回来
}

// ---- 5. 尾递归（C++ 不保证优化，这里只是演示写法）----
unsigned long long fact_tail(unsigned n, unsigned long long acc = 1)
{
    if (n <= 1) return acc;
    return fact_tail(n - 1, acc * n);
}

int main()
{
    std::cout << "=== 阶乘 ===\n";
    for (unsigned i = 0; i <= 10; i += 5)
        std::cout << i << "! = " << factorial(i) << "\n";

    std::cout << "\n=== 斐波那契：朴素 vs 记忆化 ===\n";
    std::cout << "fib_naive(30) = " << fib_naive(30) << "（已经要算几十万次）\n";

    std::vector<unsigned long long> memo(100, 0);
    std::cout << "fib_memo(90)  = " << fib_memo(90, memo) << "（瞬间出结果）\n";

    std::cout << "\n=== 汉诺塔 5 层 ===\n";
    int steps = 0;
    hanoi(5, 'A', 'B', 'C', steps);
    std::cout << "最少需要 " << steps << " 步（公式 2^n-1）\n";

    std::cout << "\n=== 尾递归写法 ===\n";
    std::cout << "fact_tail(20) = " << fact_tail(20) << "\n";

    std::cout << "\n=== 爆栈说明 ===\n";
    std::cout << "Linux 默认栈 8MB，每层递归约占几十到几百字节，\n"
              << "深度上万就有风险。真要递归几百万层，得改用显式栈（std::vector 当栈用）。\n";
    return 0;
}