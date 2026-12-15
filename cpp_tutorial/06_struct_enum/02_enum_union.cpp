// ============================================================
// 02_enum_union.cpp —— enum 和 enum class、union（共用内存）、位域
// ============================================================
#include <iostream>
#include <string>
#include <cstdint>   // 固定宽度整数，如 std::uint8_t

// ---- 1. 老式 enum：枚举值会「跑」到外层，还能悄悄当 int 用 ----
enum OldColor { RED, GREEN, BLUE };

// ---- 2. enum class：名字有作用域、类型更强（推荐）----
enum class Color : std::uint8_t { Red, Green, Blue };   // 指定用 1 字节存，省内存

// ---- 3. enum class 常用搭配：写个函数把枚举转成文字 ----
const char* to_string(Color c)
{
    switch (c) {   // 挨个比对 c 是哪个值
    case Color::Red:   return "红";
    case Color::Green: return "绿";
    case Color::Blue:  return "蓝";
    }
    return "未知";   // 万一传进来一个不认识的值
}

// ---- 4. union：所有成员共用同一块内存，同一时间只能用一个 ----
union IntOrFloat {
    std::int32_t i;
    float f;
};

// ---- 5. 位域：规定每个成员占几个二进制位，常用于协议头和硬件寄存器 ----
struct Flags {
    unsigned ready   : 1;    // 占 1 位（只能存 0 或 1）
    unsigned error   : 1;    // 占 1 位
    unsigned mode    : 2;    // 占 2 位，能存 0~3
    unsigned reserved: 4;    // 占 4 位，留着以后用
};

int main()
{
    // ---------- enum 的坑 ----------
    int v = RED;                        // 老式 enum 能直接当 int 用（危险，类型检查被绕过）
    std::cout << "老式 enum 隐式转 int: RED = " << v << "\n";
    // 两个 enum 的枚举值同名会冲突（都叫 RED 就撞了），这就是为什么要用 enum class

    // ---------- enum class：必须写全 Color::Green，不会悄悄变成 int ----------
    Color c = Color::Green;
    std::cout << "Color::Green → " << to_string(c) << "\n";
    // int bad = c;                     // ❌ 编译错误：不会偷偷帮你转成 int
    int code = static_cast<int>(c);      // ✅ 确实要转就明说
    std::cout << "显式转 int = " << code << "\n";
    std::cout << "底层类型占 " << sizeof(Color) << " 字节（指定了 uint8_t）\n";

    // ---------- union：同一块内存，用不同方式去读 ----------
    IntOrFloat u;
    u.f = 1.0f;   // 先按 float 存进去
    // 同一个内存被按 int 解释，读出来就是 float 的二进制位模式
    std::cout << "\n写入 float 1.0 后，按 int 读 = 0x" << std::hex << u.i << std::dec
              << "（1.0f 的 IEEE754 位模式 0x3f800000）\n";
    std::cout << "注意：读非最后写入的成员是未定义行为，这里只是教学演示\n";
    std::cout << "union 大小 = " << sizeof(IntOrFloat) << " 字节（等于最大成员）\n";

    // ---------- 位域：精确控制每个 bit ----------
    Flags f{};
    f.ready = 1;   // 置为 1
    f.error = 0;   // 置为 0
    f.mode = 2;    // 设成 2（二进制 10）
    std::cout << "\n位域: ready=" << f.ready << " error=" << f.error
              << " mode=" << f.mode << "\n";
    std::cout << "sizeof(Flags) = " << sizeof(Flags) << " 字节（8 个 bit 只用 1 字节）\n";
    std::cout << "坑：位域不能取地址、不同编译器布局可能不同，别用于跨平台存储\n";

    // ---------- 现代替代：std::variant（见 14 章）----------
    std::cout << "\n现代替代：std::variant<int,float> 类型安全，能存有析构函数的类型\n";
    return 0;
}
