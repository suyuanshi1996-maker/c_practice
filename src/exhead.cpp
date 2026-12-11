#include "exhead.h"
// ""表示，自己设计的包（自己工程里写的头文件）
// 备注：双引号 "" 表示从自己工程的目录里找头文件；尖括号 <> 表示找系统/标准库头文件（如 <iostream>）。
//       exhead.h 里声明了 add / day1_ex1 等函数，这里 include 之后就能直接调用。

// 对 .h 对应的函数进行了实现（生产者）
// 备注：.h 只做"声明"（相当于接口广告），真正的内容写在 .cpp 里，这段就是 add 的实现。
//       add 接收两个 int 参数，返回值也是 int。
int add(int a, int b){
    return a + b;
}

void day1_ex1(){
    // AI: 所有变量一旦定义，就需要赋初值
    // 备注：C++ 是强类型语言，变量必须"先声明类型再赋值"；定义时赋初值可避免用到内存里的"垃圾值"。

    // 强类型定义
    // 类型 变量名称 = 赋初值;
    // int num1 = 10;

    // 弱数据类型 
    // python  a = 10
    // 备注：Python 是弱类型/动态类型，写 a = 10 就行；C++ 必须显式写类型 int num1 = 10;。

    int num1 = 10;
    // 把小数点赋给int,只会保留3
    // 备注：把小数赋给 int，小数部分会被"截断"（直接丢掉，不是四舍五入），所以 num2 结果是 3。
    int num2 = 3.14;

    float fnum1 = 3.14f;
    // 双精度型
    // 备注：float 单精度（约7位有效数字，字面量加 f 后缀），double 双精度（约15~16位有效数字），精度更高。
    double dnum1 = 3.14444f;
    // 备注：这里赋的其实是 f（float）字面量，升成 double 后精度仍然受限；要更高精度应直接写 3.14444。

    // char代表字符。只能有1个。用单引号
    // 每个字符后面有一个int数字
    // ascii码
    char s = 'a';
    // 备注：char 用单引号 '' 包住一个字符；底层存的是 ASCII 码数字，'a' = 97。

    // 每种数据类型占几个字节
    // int占4个字节
    std::cout<<"int byte size = "<<sizeof(int)<<"\n";
    // float也只占4个字节
    // 备注：float 和 int 都是 4 字节，但含义不同（一个存整数，一个按 IEEE 754 存浮点数）。
    std::cout<<"float byte size = "<<sizeof(fnum1)<<"\n";

    // float也只占8个字节
    // 备注：这里注释写得不准确，是 double 占 8 字节（64位），sizeof 返回的是字节数。
    std::cout<<"double byte size = "<<sizeof(dnum1)<<"\n";

    // char只占1个字节
    std::cout<<"char byte size = "<<sizeof(char)<<"\n";

    // 计算, + - * / //
    // 备注：C++ 没有 // 这种除法运算符，除法用 / 表示；整数相除结果仍为整数（向 0 截断）。
    // int num1 = 10
    num1++; // num1 += 1

    std::cout<<"num1++ = "<<num1<<"\n";
    // 备注：num1++ / ++num1 单独成行时效果完全相同，都等价于 num1 = num1 + 1（或 num1 += 1）。

    
    ++num1; 
    std::cout<<"++num1 = "<<num1<<"\n";
    // 备注：区别只在"混进表达式"时体现——i++ 先用后加，++i 先加后用，下面对比演示。

    int num11 = 10;
    // 后置+1。这行执行后+1
    std::cout<<"num11++ = "<<num11++<<"\n"; // 10-》跳到下一行就是11
    // 备注：num11++ 先把当前值 10 输出，再执行 +1，所以打印 10；此刻 num11 已变成 11。
    // 前置+1。先+1,再执行此行
    std::cout<<"++num11 = "<<++num11<<"\n"; // 12
    // 备注：++num11 先 +1（11 -> 12），再输出，所以打印 12。
}

void day1_ex2(){
    int arr1[] = {1, 2, 3, 4, 5}; // 常用
    // 备注：[] 不写大小，编译器会根据花括号元素数量自动推断为 5；数组下标从 0 开始，范围 0~4。
    double arr2[5] = {12.8, 22.0, 23.6, 24.4, 25.3};
    // 备注：显式指定长度 5 的 double 数组；元素类型必须一致，不能混着 int、double、string。这里 arr2 暂未使用。
    char hi[] = "hello";
    // 备注：字符串字面量实际占 6 字节 = 5 个字符 + 末尾自动补的 '\0' 结束符，所以 sizeof(hi)=6。
    for (int i=0; i<sizeof(arr1)/sizeof(int); i++){
        // 备注：sizeof(arr1)=整个数组字节数=5*4=20，除以 sizeof(int)=4，得到元素个数 5。
        arr1[i] = arr1[i] * 100;
        std::cout<<arr1[i]<<"\n";
    }
    std::cout<<arr1<<"\n"; //数组不能直接输出。只能通过索引访问。i=0开始。i<20/4。每次+1
    // 备注：注意！cout<<arr1 输出的是首元素的内存地址（十六进制），不是数组内容；
    //       数组没有"直接整体输出"的语法，必须循环用下标 arr1[i] 逐个打印。
    for(int i=sizeof(hi)/sizeof(char)-1; i>=0; i--){
        // 备注：i 从 5 递减到 0，跳过末尾的 '\0'，从最后一个字母 'o' 倒着打印 -> 输出 olleh。
        std::cout<<hi[i]<<"\n";
    }

}

double GLOABNUM = 1000;
// 备注：这里给头文件里 extern 声明的全局变量 GLOABNUM 真正"赋初值"（定义）。全局变量定义在函数外，
//       作用域覆盖整个文件，任何函数都能读写它。
void day2_ex1(){
    // const表示是一个常量
    // 只读
    // 备注：const 修饰的变量是"常量"，一旦初始化就不可再修改，编译期会检查，改它直接报错。
    const std::string NAME = "WAHAHA";
    const double MONEY = 1200000;
    std::cout<<PI;
    // 备注：PI 是头文件里 #define PI 3.14 的宏，编译时做纯文本替换（PI -> 3.14），宏没有类型。
    std::cout<<"\n";
    std::cout<<NUMCOUNT // 备注：注意！宏定义是 #define NUMCOUNT 9000;（自带了分号），所以这里的文本替换结果是 std::cout<<9000;，
    //       恰好能编译，但这种"宏里带分号"的写法是很糟糕的风格，容易让人漏写分号。
    std::cout<<"\n";
    // 备注：cout 输出的内容不加 "\n" 会全部挤在同一行，无法换行。

    std::cout<<"全局变量的初始值:"<<GLOABNUM;
    // 备注：全局变量 GLOABNUM 初值为 1000。
    std::cout<<"\n";
    
    std::cout<<"++GLOABNUM:"<<++GLOABNUM;std::cout<<"\n";
    // 备注：对全局变量做前置自增：先 +1 再输出，所以这里打印 1001。

    std::cout<<"++STATICNUM:"<<++STATICNUM;std::cout<<"\n";
    // 备注：STATICNUM 来自头文件 static double STATICNUM = 10;，静态变量存在静态区，生命周期贯穿整个程序，
    //       且头文件经 #ifndef 防重复包含，整个程序只有一份；前置自增后输出 11。
}

void day2_ex2(){
    // <double>表示这个容器，只能存double类型
    // 备注：vector 是 STL 里的动态数组，<> 里写元素类型；它自动管理内存，可以边用边增长。
    std::vector<std::string> arrStr;
    std::vector<double> arrDouble;
    // 备注：创建两个空 vector，初始长度（size）都是 0，无需指定大小。

    arrStr.push_back("w1"); // list.append("w1")
    // 备注：push_back() 在末尾追加一个元素，相当于 Python 的 list.append()。
    arrStr.push_back("w2");std::cout<<"\n";
    std::cout<<"arrStr len = "<<arrStr.size()<<"\n";
    // 备注：size() 返回当前元素个数，这里应为 2。

    for(int i=0; i<10; i++){
        // 备注：循环往 arrDouble 里依次追加 0, 10, 20, ..., 90，共 10 个元素。
        arrDouble.push_back(i * 10);
    }

    for(int i=0; i<10; i++){
        std::cout<<arrDouble[i]<<"—————";
        // 备注：和数组一样用下标 arrDouble[i] 访问元素（下标从 0 起）；访问前可用 size() 判断防止越界。
    }
    std::cout<<"\n";

    for(int i=0; i<10; i++){
        arrDouble[i] = arrDouble[i] - 10;
        std::cout<<arrDouble[i]<<"__";
        // 备注：下标也可以"赋值修改"元素，把 0,10,...,90 各自减 10，得到 -10, 0, 10, ..., 80。
    }
    arrStr.clear();std::cout<<"\n"; 
    arrDouble.clear();std::cout<<"\n";
    // 备注：clear() 清空容器所有元素，size() 变回 0；但已申请的内存（capacity）不一定立即归还系统。
}

void day2_ex3(){
    // 创建一个结构体对象
    // int age
    PersonStruct p1;
    p1.height = 180;p1.name = "wahaha";p1.age = 33;p1.married = 0;
    // 结构体的变量需要初始化

    std::cout<<p1.name <<" 身高"<< p1.height <<"cm"<<
    " 今年 :"<<p1.age <<" 婚否: "<<p1.married<<"\n";

    std::cout<< " 2027 "<<"\n";
    p1.age++;
    p1.married += 1;

    std::cout<<p1.name <<" 今年 :"<<p1.age <<" 婚否: "<<p1.married<<"\n";

    StudentFromPerson stu;
    stu.person = p1; // 传父结构体对象
    stu.class_num = "三年级.四班";
    stu.score = 80.0;

    std::cout<<stu.person.name <<
    " 的孩子在"<<stu.class_num<< "考了"<<stu.score<<"\n";
// 结构体嵌套当成是关系网架，关系网里的对象可以互相访问。
    PersonStructV2 old_boss;
    old_boss.name = "陈工孟";
    old_boss.age = 70.0;
    old_boss.married = 0;
    old_boss.speak("wahaha");

    StudentFromPersonV2 empolyee;
    empolyee.person = old_boss;
    empolyee.person.speak("子结构对父结构体中的函数进行了继承");
}



// 写法	大白话	
// &a	a 住几号房？（取地址）	
// p	纸条上写的门牌号是几（指针本身的值）	
// *p	按纸条找过去，把东西拿出来/放进去（解引用）	
void day3_ex1(){ 
    double num_a = 30;
    std::cout<<"获取num_a的内存地址:"<<&num_a<<"\n"; // &a 取地址
    double* ptr_num_a = &num_a;
    std::cout<<"获取double* ptr_num_a的内存地址:"<<ptr_num_a<<"\n";
    // 定义一个double指针, 只能绑定地址，不能赋具体值
    // 因为指针只存地址(门牌号)，不能存具体的值

    num_a = 40; // 此时ptr_num_a地址存储的值为40
    std::cout<<"获取num_a:"<<num_a <<",*ptr_num_a=" <<*ptr_num_a<<"\n"; // *p 按纸条找过去，把东西拿出来/放进去（解引用）
    *ptr_num_a = 50;
    std::cout<<"获取num_a:"<<num_a <<",*ptr_num_a=" <<*ptr_num_a<<"\n";std::cout<<"\n";

}

void day3_ex2(){ 
    // 指针与数组之间的关系
    // 数组可以当成是一个地址，也可以当成是一个指针
    double arr1[] = {1,2,3,4,5,6,7};
    std::cout<<arr1<<"\n"; //0x7fffffffd190 即是整个数组的首地址，也是第一个元素的地址
    std::cout<<*arr1<<"\n"; // 输出1, 也可以用下标法访问
    std::cout<<arr1+1<<"\n"; // 输出2所在的内存地址
    std::cout<<*(arr1+1)<<"\n"; //输出2, 也可以用下标法访问
    std::cout<<&arr1[1]<<"\n"; // 输出2所在的内存地址
    std::cout<<arr1[1]<<"\n";  // 输出2

    std::cout<<"--------------\n";std::cout<<"\n";
    for(int i=0; i<sizeof(arr1)/sizeof(double); i++){
        std::cout<<"地址 ="<<arr1+i <<" , 存储值 = "<<*(arr1+i)<<"\n";
        // 下标法访问
        arr1[i] = arr1[i] * 100;
        std::cout<<"下标法：地址 ="<<arr1+i <<" , 存储值 = "<<*(arr1+i)<<"\n";
        *(arr1+i) = *(arr1+i) * 0.1;
        std::cout<<"指针法：地址 ="<<arr1+i <<" , 存储值 = "<<*(arr1+i)<<"\n";
    }
    std::cout<<"\n";
}


void day3_ex3(){ 
    // 指针与结构体
    PersonStruct p1;
    p1.height = 180;p1.name = "wahaha";p1.age = 33;p1.married = 0; // 结构体的变量需要初始化
    std::cout<<p1.name <<" 身高"<< p1.height <<"cm"<<" 今年 :"<<p1.age <<" 婚否: "<<p1.married<<"\n";

    PersonStruct *ptr_p1 = &p1; // 指针可以指向任何类型的变量
    std::cout<<"PersonStruct sizeof = "<<sizeof(p1)<<"\n";
    std::cout<<"*ptr_p1 sizeof = "<<sizeof(*ptr_p1)<<"\n";
    std::cout<<"ptr_p1 sizeof = "<<sizeof(ptr_p1)<<"\n"; //指针永远是8字节大小，因为指针只存地址(门牌号)，不能存具体的值
    double *ptr_num = &p1.age;
    std::cout<<"*ptr_num sizeof = "<<sizeof(*ptr_num)<<"\n";
    std::cout<<"ptr_num sizeof = "<<sizeof(ptr_num)<<"\n";//指针永远是8字节大小，因为指针只存地址(门牌号)，不能存具体的值


    // ->访问指针下的某个成员。
    // 结构指针，类指针，函数指针
    ptr_p1->age = 40;
    std::cout<<ptr_p1->name <<" 今年 :"<<ptr_p1->age <<" 婚否: "<<ptr_p1->married<<"\n"; 
}


void day3_ex4(){
    // 针对定长数组. numpy
    // array[行][列]
    double arryNum1[2][3] = {{1,2,3},{2,3,4}};
    // 行可以不写。列一定要长。自动推断为2x4
    double arryNum2[][4] = {{1,2,3,4},{5,6,7,8}};
    // 1x4 {{1,2,4,0}}
    // 当不够的时候自动补0
    double arryNum3[][4] = {1,2,4};

    for(int row=0; row<sizeof(arryNum1)/sizeof(arryNum1[0]);row++){
        for(int cols=0; cols<sizeof(arryNum1[0])/sizeof(double);cols++){
            arryNum1[row][cols] = arryNum1[row][cols] * 10;
        }
    }

    for(int row=0; row<sizeof(arryNum1)/sizeof(arryNum1[0]);row++){
        for(int cols=0; cols<sizeof(arryNum1[0])/sizeof(double);cols++){
            std::cout<<"arr["<<row<<"]["<<cols<<"] = "<<arryNum1[row][cols]<<" ";
        }
        std::cout<<"\n";
    }

}

void day3_ex5(){
    // 不定长的二维数组
    // [[[]]]
    std::vector<std::vector<double>> arr2d;

    // 10行10列
    for(int j=0;j<10;j++ ){
        // 1行10列
        std::vector<double> arr1d;
        for(int i=0;i<10;i++){
            arr1d.push_back(i);
        }
        arr2d.push_back(arr1d);
    }

    for(int row=0; row<arr2d.size(); row++){
        for(int col=0; col<arr2d[row].size(); col++){
            arr2d[row][col] = arr2d[row][col] * 10;
            std::cout<<"arr["<<row<<"]["<<col<<"] = "<<arr2d[row][col]<<" ";
        }
        std::cout<<"\n";
    }

}

void day3_ex6(){
    double arryNum1[2][3] = {{1,2,3},{22,3,4}};
    // 结果0：:0x7fffffffd190
    // 结果1：0x7fffffffd190
    // 结果2：1

    // 整个数组的首地址
    std::cout<<"结果0：:"<<arryNum1<<"\n";
    // 第0行的首地址
    std::cout<<"结果1："<<*arryNum1<<"\n";
    std::cout<<"结果2："<<*(*arryNum1)<<"\n";

    // 第1行的首地址
    std::cout<<"结果3："<<*(*(arryNum1+1))<<"\n";

    for(int i=0; i<2; i++){
        for(int j=0; j<3; j++){
            // *(arryNum1+i) 控制行的首地址
            // *(arryNum1+i) + j 对应行列的地址
            std::cout<< *(*(arryNum1+i) + j)<< " ";
        }
        std::cout<<"\n";
    }
}
