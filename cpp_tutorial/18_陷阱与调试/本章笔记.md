# 第 18 章 · 常见坑与未定义行为

## 本章目标
- 认识 C++ 里最容易踩的 10 个坑
- 学会用工具（`-fsanitize`、valgrind）把它们抓出来
- 建立"这段代码可能 UB"的直觉

## 坑 1：未定义行为（UB）不是"结果不确定"，是"编译器可以随便来"

```cpp
int x = 0;
int y = x++ + ++x;      // ❌ UB，C++17 前连顺序都不定
```
UB 的几种表现：看起来正常、偶尔崩、开了优化才崩、只在别人电脑上崩。**这就是最难查的 bug。**

典型 UB 清单：
- 有符号整数溢出（`INT_MAX + 1`）
- 空指针解引用、数组越界
- 悬垂指针/引用（指向已销毁对象）
- 未初始化变量的读取
- 同一表达式里多次修改同一变量
- `delete` 后再用、`delete` 两次
- 迭代器失效后继续用

## 坑 2：悬垂指针与悬垂引用

```cpp
int* p;
{ int x = 1; p = &x; }     // x 已死
*p = 2;                    // ❌ UB

std::string& r = make_string();   // 返回局部变量的引用 → 悬垂
```

**排查**：`-fsanitize=address` 会直接报 `stack-use-after-scope`。

## 坑 3：迭代器失效

| 容器 | 什么操作会让迭代器失效 |
|---|---|
| `vector` | 任何导致扩容的操作（`push_back`/`insert`/`resize`）；`erase` 使被删位置之后全部失效 |
| `deque` | 中间插入/删除 |
| `map`/`set` | 只有被删的那个失效（其他不受影响） |
| `unordered_map` | `rehash` 后全部失效 |

```cpp
for (auto it = v.begin(); it != v.end(); ++it)
    if (*it == 3) v.erase(it);      // ❌ erase 后 it 失效，++it 是 UB
// ✅ 正确：it = v.erase(it);
// ✅ 或者用 erase-remove 惯用法
```

## 坑 4：`sizeof` 数组参数退化

```cpp
void f(int a[10]) { sizeof(a); }    // ❌ 等于 sizeof(int*)，不是 40
```
传数组请用 `std::span` 或 `std::array` 引用。

## 坑 5：浮点数比较

```cpp
if (0.1 + 0.2 == 0.3)      // ❌ 通常是 false
```
用 `std::abs(a - b) < 1e-9`，或 `std::abs(a-b) <= 1e-9 * std::max({1.0, abs(a), abs(b)})`。

## 坑 6：`std::string` 的 `c_str()` 生命周期

```cpp
const char* p = (s + "x").c_str();   // ❌ 临时 string 已销毁
```

## 坑 7：隐式转换导致的意外

```cpp
std::vector<int> v(10, 0);      // 10 个 0
std::vector<int> w{10, 0};      // 2 个元素：10 和 0
```
花括号优先选 `initializer_list`，写错就是逻辑 bug。

## 坑 8：`std::move` 后再用

```cpp
auto a = std::move(b);
std::cout << b;      // 合法但值是"未指定"，不要依赖
```

## 坑 9：构造函数/析构函数里调用虚函数

构造期间虚表还是基类的，调不到派生实现；析构期间同理。要"构造后回调"就用两段式 init 或工厂函数。

## 坑 10：多线程共享 `std::string` / `vector` 不加锁

`operator[]` 和 `push_back` 都不是线程安全的。两个线程同时 `push_back` 会直接踩坏内部指针。

## 工具清单（务必会用）

```bash
# 地址/越界/悬垂
g++ -std=c++20 -g -fsanitize=address,undefined demo.cpp -o demo && ./demo

# 数据竞争
g++ -std=c++20 -g -fsanitize=thread demo.cpp -o demo && ./demo

# 内存泄漏（Linux）
valgrind --leak-check=full ./demo

# 静态检查
clang-tidy demo.cpp -- -std=c++20
cppcheck --enable=all demo.cpp
```

**记住一句话：`-Wall -Wextra` 是底线，sanitizer 是日常，valgrind 是兜底。**