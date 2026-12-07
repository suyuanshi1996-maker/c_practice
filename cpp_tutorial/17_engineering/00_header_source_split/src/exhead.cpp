#include "exhead.h"
// " " 表示引用自己工程里设计的头文件（非系统包）

// 对 .h 里声明的 add 进行“实现”（生产者：真正产出功能的一方）
int add(int a, int b) {
    return a + b;
}