#include "exhead.h"

// main 是消费者：看到 .h 的声明就能调用 add，不用关心后厨怎么实现
int main() {
    std::cout << add(2, 3) << "\n";
    return 0;
}