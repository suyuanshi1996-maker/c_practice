# 第 16 章 · 流与文件

## 本章目标
- 会用 `fstream` 读写文本/二进制文件，并处理失败情况
- 会用 `stringstream` 做字符串与数值的互转、拆分行
- 知道 C++20 `std::format` 怎么替代 `printf` 风格的格式化

## 核心要点

**1. 三种文件模式**
```cpp
std::ifstream in("a.txt");                                  // 读（默认 text）
std::ofstream out("a.txt");                                 // 写（默认截断！）
std::ofstream app("a.txt", std::ios::app);                  // 追加
std::fstream io("a.bin", std::ios::in | std::ios::out | std::ios::binary);
```

**2. 必须检查打开是否成功**：`if (!in) { ... }`。文件不存在时 `ifstream` 不会抛异常（除非开了 `exceptions()`）。

**3. 读文件的三种方式**
```cpp
while (in >> word) {}                       // 按空白分词
while (std::getline(in, line)) {}           // 按行
std::string all((std::istreambuf_iterator<char>(in)), {});   // 一次读完
```

**4. 写文件后必须 close 或让对象析构**，否则缓冲区可能没刷盘。要立刻生效可 `out.flush()`。

**5. `stringstream` 是万能胶水**：`std::stoi` 失败会抛异常，用 `stringstream` 可以"尝试解析，失败返回 false"。
```cpp
std::istringstream iss("42 abc");
int a; std::string s;
if (iss >> a >> s) { ... }
```

**6. 二进制读写**：`write((char*)&obj, sizeof(obj))` + `read`。**只对 POD 类型安全**，含 `std::string`/指针的结构体不能这么写（要把长度和内容分开存）。

**7. 格式化**
| 方式 | 评价 |
|---|---|
| `printf` | 快，但类型不安全（`%d` 配 `double` 直接 UB） |
| `ostream` + `iomanip` | 类型安全，啰嗦 |
| `std::format`（C++20） | 类型安全 + 简洁，首选 |

**8. 大文件处理**：不要一次读进内存，按行流式处理；缓冲区大小用 `pubsetbuf` 或直接一次读 64KB 块。