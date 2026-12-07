#include "exhead.h"
// ""表示，自己设计的包（自己工程里写的头文件）

// 对 .h 对应的函数进行了实现（生产者）
int add(int a, int b){
    return a + b;
}

void day1_ex1(){
    // AI: 所有变量一旦定义，就需要赋初值

    // 强类型定义
    // 类型 变量名称 = 赋初值;
    // int num1 = 10;
    
    // 弱数据类型 
    // python  a = 10

    int num1 = 10;
    // 把小数点赋给int,只会保留3
    int num2 = 3.14;

    float fnum1 = 3.14f;
    // 双精度型
    double dnum1 = 3.14444f;

    // char代表字符。只能有1个。用单引号
    // 每个字符后面有一个int数字
    // ascii码
    char s = 'a';

    // 每种数据类型占几个字节
    // int占4个字节
    std::cout<<"int byte size = "<<sizeof(int)<<"\n";
    // float也只占4个字节
    std::cout<<"float byte size = "<<sizeof(fnum1)<<"\n";

    // float也只占8个字节
    std::cout<<"double byte size = "<<sizeof(dnum1)<<"\n";

    // char只占1个字节
    std::cout<<"char byte size = "<<sizeof(char)<<"\n";

    // 计算, + - * / //
    // int num1 = 10
    num1++; // num1 += 1 

    std::cout<<"num1++ = "<<num1<<"\n";

    
    ++num1; 
    std::cout<<"++num1 = "<<num1<<"\n";

    int num11 = 10;
    // 后置+1。这行执行后+1
    std::cout<<"num11++ = "<<num11++<<"\n"; // 10-》跳到下一行就是11
    // 前置+1。先+1,再执行此行
    std::cout<<"++num11 = "<<++num11<<"\n"; // 12
}

void day1_ex2(){
    int arr1[] = {1, 2, 3, 4, 5}; // 常用
    double arr2[5] = {12.8, 22.0, 23.6, 24.4, 25.3};
    char hi[] = "hello";
    for (int i=0; i<sizeof(arr1)/sizeof(int); i++){
        arr1[i] = arr1[i] * 100;
        std::cout<<arr1[i]<<"\n";
    }
    std::cout<<arr1<<"\n"; //数组不能直接输出。只能通过索引访问。i=0开始。i<20/4。每次+1
    for(int i=sizeof(hi)/sizeof(char)-1; i>=0; i--){
        std::cout<<hi[i]<<"\n";
    }

}