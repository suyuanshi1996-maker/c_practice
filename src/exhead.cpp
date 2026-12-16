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
    p1.height = 180;p1.name = "wahaha";p1.age = 33;p1.is_married = 0;
    // 结构体的变量需要初始化

    std::cout<<p1.name <<" 身高"<< p1.height <<"cm"<<
    " 今年 :"<<p1.age <<" 婚否: "<<p1.is_married<<"\n";

    std::cout<< " 2027 "<<"\n";
    p1.age++;
    p1.is_married += 1;

    std::cout<<p1.name <<" 今年 :"<<p1.age <<" 婚否: "<<p1.is_married<<"\n";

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
    old_boss.is_married = 0;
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
    p1.height = 180;p1.name = "wahaha";p1.age = 33;p1.is_married = 0; // 结构体的变量需要初始化
    std::cout<<p1.name <<" 身高"<< p1.height <<"cm"<<" 今年 :"<<p1.age <<" 婚否: "<<p1.is_married<<"\n";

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
    std::cout<<ptr_p1->name <<" 今年 :"<<ptr_p1->age <<" 婚否: "<<ptr_p1->is_married<<"\n"; 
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
    // ============ 不定长二维数组（vector 嵌套） ============
    // 定长数组的行列必须在编译期写死；而 vector 支持运行时动态增删
    // 结构像 [[],[]]，是一个"装着一维 vector 的 vector"：
    //   外层 arr2d   -> 装"行"的容器
    //   内层 vector  -> 每一行本身是又一个 vector
    std::vector<std::vector<double>> arr2d;

    // ============ 构造阶段：搭出一个 10 行 10 列的表 ============
    // 外层循环 j 控制"行数"（要生成 10 行）
    for(int j=0;j<10;j++ ){
        // 每行先临时造一个空的"一维 vector"，准备作为第 j 行的内容
        std::vector<double> arr1d;
        // 内层循环 i 控制"这行有多少列"（每行装 10 个数）
        for(int i=0;i<10;i++){
            arr1d.push_back(i);  // push_back 在行尾逐个追加元素：0,1,2,...,9
        }
        // 把拼好的这一行看作一个整体，追加到外层 arr2d 的末尾，形成"第 j 行"
        arr2d.push_back(arr1d);
    }

    // ============ 使用阶段：遍历并修改/打印 ============
    // 与定长数组不同：这里用 .size() 在运行时动态取大小
    // arr2d.size()         = 外层元素个数 = 行数（=10）
    for(int row=0; row<arr2d.size(); row++){
        // arr2d[row].size() = 第 row 行这个"内层 vector"的元素个数 = 列数（=10）
        // 因为每一行是独立的对象，行与行的列数甚至可以不同（正是"不定长"的意义）
        for(int col=0; col<arr2d[row].size(); col++){
            // arr2d[row][col]：先用 arr2d[row] 取出第 row 行，再取该行第 col 个元素
            // 这里同样先取出、乘 10、写回
            arr2d[row][col] = arr2d[row][col] * 10;
            std::cout<<"arr["<<row<<"]["<<col<<"] = "<<arr2d[row][col]<<" ";
        }
        // 每行打印完换行，输出效果与 day3_ex4 的定长数组一致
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

void day4_ex7(){

    int a = 10, b = 20;
    // ptr_num ->a的地址
    int* ptr_num = &a;

    *ptr_num = 100; // a, *ptr_num都变成了100
    //赋值
    *ptr_num = b; // a, *ptr_num, b = 20

    // 指针的指向关系发生了变化.

    ptr_num = &b; // ptr_num指向b

    *ptr_num = 3333; // a = 20, b = 3333 , *ptr_num = 3333


}
// c的面试问题：常量指针，指针常量？
void day4_ex8(){
    int a = 10, b = 30;

    // 常量指针, 只读指针，可以换地址，但不能通过*p1 = value
    const int *p1 = &a;  // 实际锁定的就是值，因为 *p1 是常量
//  常量   指针  英文字和含义按顺序对应的，常量在前，则赋值常量不能变。
    // *p1 = 100;
    p1 = &b;  // 换绑定地址
    b = 300; // *p1 和b = 300, a = 10
    std::cout<<"常量指针：b="<<b<<",*p1="<<*p1<<",a="<<a<<"\n";

    // 指针常量
    int num_a = 3000, num_b = 4000;
    // 指针常量，不能换地址。可以赋值。避免了，指针指向的变动
    int* const p2 = &num_a;  // 实际锁定的就是地址&num_a，因为 p2 是纯指针，没有*解析值
//  指针 常量  英文字和含义按顺序对应的，指针在前，则指针绑定地址不能变。

    // p2 = &num_b;
    *p2 = 3000 * 10;
    num_a++;

    // 双绑定：常量绑定，只能通过p3进行访问
    const int* const p3 = &num_b; // 既是常量指针，又是指针常量，既不能换地址，也不能通过 *p3 改值

}

double get_money(double day, double how_much){

    return day * how_much;
}

// 用参数"造"一个结构体再返回（工厂函数）
// 备注：函数名叫 create_person（创建一个人），三个参数分别是年龄/姓名/身高；
//       C++ 里结构体可以做返回值，等于"进来三个零件，出去一个装好的成品"。
//       注意函数名相同但参数列表不同，是同名重载（下面还有 create_person(PersonStruct) 版本）。
struct PersonStruct create_person(
    double age, std::string name, double height){

        struct PersonStruct p1;  // 先声明一个空结构体（此时成员是垃圾值，必须逐个赋值）
        p1.age = age;  // 把传入的年龄 age 填进结构体的 age 字段
        p1.height = height;  // 把传入的身高 height 填进 height 字段
        p1.name = name;  // 把传入的姓名 name 填进 name 字段
        // 备注：结构体成员类型和传入参数类型要一致（age/height 是 double，name 是 string）。

        return p1;  // 把填好数据的结构体返回给调用方

}
// 模拟结婚：传入一个"人"，把婚姻状态标记为已婚，再把这个"人"返回
// 备注：这也是同名重载——和上面的 create_person(double, string, double) 函数名相同，
//       但这里参数是一个 PersonStruct，编译器靠"参数类型"自动区分该调用哪个版本。
//       注意 p1 是"按值传参"，函数拿到的是拷贝，改的只是副本；
//       外面原来的变量不会变，想更新外部数据必须用返回值接收：p1 = create_person(p1);
PersonStruct create_person( PersonStruct p1){

    std::cout<< "p1 处理完后又返回结构体\n";
    // 备注：只打印一句提示，证明函数执行过了，不影响最终结果。
    if(p1.is_married == false){  // 如果还没结婚（false）
        p1.is_married = true;  // 就把婚姻状态改成 true（已婚）
    }
    // 备注：加 if 判断是为了"幂等"，已经结过婚的人不会重复设置。
    return p1;  // 把更新后的结构体返回给调用方

}

// 模拟结婚（带彩礼版）：给一个"人"结婚，同时打印婚后增加的财产
// 备注：第三个重载版本——函数名还是 create_person，参数变成 (PersonStruct, double)。
//       注意返回值是 void（什么都不返回），而且 p1 仍是"按值传入的副本"，
//       所以函数内部把 p1.is_married 改成 true 是改在副本上，外面的变量不受影响！
//       ⚠️ 这是初学者常踩的坑：想把结婚状态真的改掉，必须用返回值接，或改用引用/指针传参。
void create_person( PersonStruct p1,double money){
    if(p1.is_married == false){  // 如果还没结婚（false）
        p1.is_married = true;  // 改成已婚（true）——但是只改了副本，外面不生效
    }
    // 备注：p1 按值传入，函数结束`副本`销毁，外部传入的变量仍是单身。
    std::cout<<"结婚财产变得更多:"<<money<<"\n";
    // 备注：纯输出演示，把传入的"彩礼" money 打印出来。
}

double get_money(
    double day, 
    double num, 
    double dd, double aa){

        return day * num * dd * aa;
}

// 占位形参演示：第二个参数只写类型 int，不给名字
// 备注：C++ 允许"有类型无名"的形参（这里第二个参数就叫占位形参）。
// 它的作用不是参与计算，而是让函数"多一个参数"来区分重载、或预留接口格式。
// 调用时必须照样传一个 int 进来（如 fun_占位形参(1, 0)），但函数内部用不到它。
void fun_占位形参(double a, int){
    // fun_占位形参(1, 0);
    // 备注：这一行是被注释掉的调用示例——传 double 1 和 int 0，函数体是空的，无任何输出。
}

// get_money(1,100);
// 1 * 100

// get_money(1,100,1);
// 1 * 100 * 1

// get_money(1,100,1,10);
// 1 * 100 * 1 * 10


// V1：用"非 const 指针"传入账号/密码
// 备注：三个形参都是 string* 指针（存的是地址），函数内用 *user 解引用读写指针指向的那份数据。
//       所以这里改 *user、*pwd 会直接改到调用方传入的变量（相当于把地址递进去改原件）。
// 小结：msg 负责"写回结果"，user/pwd 会被追加 " wahaha"——灵活，但容易误改调用方的数据。
void loginIn(std::string* user, std::string* pwd, std::string *msg){
    // && 是逻辑与"并且"；*user 取值、*pwd 取值，两边都相等才为真。
    // 注意：比较对象是 admin / 123456，而调用方真实账号是 qwen，所以本例必然走 else 分支。
    if(*user == "admin" && *pwd == "123456"){
        *msg = "登录成功\n";  // 通过 msg 指针，把结果"写回"调用方的字符串里
    }else{
        *msg = "登录失败\n";  // 通过 msg 指针，把结果"写回"调用方的字符串里
    } 
    // ⚠️ 注意！V1 的指针没有 const 修饰，函数可以改原件
    *user = *user + " wahaha";  // 调用方的 user 被改成 "<原值> wahaha"
    *pwd  = *pwd  + " wahaha";  // 调用方的 pwd  被改成 "<原值> wahaha"
}

// V2：用 const 指针限制"只读"
// user、pwd 写成 const std::string*，表示"指针指向的内容不可修改"
// 在函数里写 *user = xxx 编译会直接报错，这是对参数的"只读保护"。
// ⚠️ const 防的是"函数内再改"，并不能还原调用方此前已经被改过的值（见 get_loginIn 第 2 次调用）。
void loginInV2(
    const std::string* user, // 只读指针，不能改原件
    const std::string* pwd,  // 只读指针，不能改原件
    std::string *msg){ // 只写指针，可以改原件

    if(*user == "admin" && *pwd == "123456"){
            *msg = "登录成功\n";  // 只写结果，不碰 user/pwd
        }else{
            *msg = "登录失败\n";
        } 
    }

    
// V3：值传递 + const，最安全
// user、pwd 不再是指针，而是按值拷贝进来的 const std::string 副本。
// 函数体直接用变量名 user / pwd（不用 * 解引用），因为拷贝怎么改都不影响外面的变量。
// const 保证副本在函数内也只读；只剩 msg 一个指针用于回写结果。
// 代价：每次调用会多一次字符串拷贝（参数较小时可忽略）。
void loginInV3(
    const std::string user, // 只读值，不能改原件
    const std::string pwd,  // 只读值，不能改原件
    std::string *msg){ // 只写指针，可以改原件

    if(user == "admin" && pwd == "123456"){
            *msg = "登录成功\n";
        }else{
            *msg = "登录失败\n";
        } 
    }

// 调用实现：演示三个版本怎么被调用
// 先看结论：真实账号是 "qwen"，而三个函数都拿它和 "admin" 比较，
//           所以下面三次 successMsg 的输出全都是"登录失败"。
//           本例重点不在"登录是否成功"，而在三种传参方式对"原件"的不同影响。
void get_loginIn(){
    std::string user = "qwen";  // 真实账号（不是 admin，登录必然失败）
    std::string pwd = "123456";  // 真实密码
    std::string successMsg = "";  // 结果字符串：初始为空，调用后由函数通过 msg 指针"写回"
    // 备注：给 loginIn 系列传一个"结果字符串"的地址，函数把登录结果写进 successMsg。

    // ── 第 1 次：V1，非 const 指针（会改原件）──
    loginIn(&user, &pwd,&successMsg);  // 传地址 -> 调用 V1（非const指针，会篡改原件）
    std::cout<<successMsg<<"\n";  // 第 1 次输出："登录失败"（V1 已通过 *msg 写回，不再是空串）
    std::cout<<user<<"\n";  // 已被 V1 改成了"qwen wahaha"
    std::cout<<pwd<<"\n"<< std::endl;  // 已被 V1 改成了"123456 wahaha"

    // ── 第 2 次：V2，const 指针（只读，不篡改）──
    // 此时传入的 user/pwd 是"被 V1 改过"的值：qwen wahaha / 123456 wahaha，
    // 依旧不等于 admin / 123456 -> 结果还是"登录失败"。
    // 关键：const 只保证 V2 不再继续改，无法把 V1 造成的修改"还原"。
    loginInV2(&user,&pwd,&successMsg);  // 传地址 -> 调用 V2（const指针，只读不篡改）
    std::cout<<successMsg<<"\n"<< std::endl;  // 第 2 次输出："登录失败"（successMsg 是"覆盖"，不是追加）

    // ── 第 3 次：V3，值传递 + const（拷贝，最安全）──
    // 按值拷贝得到同样的 qwen wahaha / 123456 wahaha 副本，比较依旧失败；
    // 好处：副本在函数里怎么改都影响不到外面的 user/pwd。
    loginInV3(user,pwd, &successMsg);  // 直接传值 -> 调用 V3（拷贝，更安全）
    std::cout<<successMsg<<"\n"<< std::endl;  // 第 3 次输出："登录失败"
    // 小提示：successMsg 自身已带 "\n"，cout 后面又接了 "\n"/endl，所以终端里每条结果后还会多出空行。
}



void day4_ref_ex1(){  // 定义引用示例函数
    int num_a = 10, num_b = 20;  // 定义引用 ref_num 并绑定到 num_a（两者共用同一块内存）
    int &ref_num = num_a;  // 引用不能直接赋值，只能引用同一个地址，达到内存共享的效果。num_a别名（外号）ref_num；
    ref_num = 100;  // 2个变量在内存空间中是一样的：通过引用把值改为 100，num_a 也会变成 100
    std::cout<<ref_num <<" " << num_a<<"\n";  // 输出 ref_num 和 num_a，都会是 100
    num_a = 1000;  // 直接修改 num_a 为 1000
    std::cout<<ref_num <<" " << num_a<<"\n";  // 输出 ref_num 和 num_a，都会是 1000（证明是同一块内存）

    ref_num = num_b;  // 不是将 num_b 别名为 ref_num，而是将 num_b 赋值给 ref_num（即赋给 num_a，值为 20），引用不会改绑

    std::cout<<ref_num <<" " << num_a<<"\n";  // 输出 ref_num 和 num_a，都会是 20
    //ref_num = &num_a; //取num_a地址，赋给引用。错误用法

}  // day4_ref_ex1 结束
void loginInV4(  // 定义登录函数 V4：user/pwd 用引用，msg 用指针
    std::string& user,  // 引用参数 user：可直接修改外部实参，投进来必须也是 std::string 变量
    std::string& pwd,  // 引用参数 pwd：可直接修改外部实参，投进来必须也是 std::string 变量
    std::string* msg){  // 指针参数 msg：用于回传登录结果，投进来必须是 std::string 变量的地址
        if(user == "admin" && pwd == "123456"){  // 判断用户名和密码是否匹配
            *msg = "登录成功\n";  // 解引用指针，写入“登录成功”
        }else{  // 账号或密码不正确时
            *msg = "登录失败\n";  // 解引用指针，写入“登录失败”
        }  // if-else 结束
        user = user +"wahaha";  // 修改 user 引用，外部实参同步改变
        pwd = pwd +"wahaha";  // 修改 pwd 引用，外部实参同步改变
    }  // loginInV4 结束

void loginInV5(  // 定义登录函数 V5：user/pwd 用 const 引用，msg 用引用
    const std::string& user,  // const 引用参数 user：只能读不能改，避免拷贝
    const std::string& pwd,  // const 引用参数 pwd：只能读不能改，避免拷贝
    std::string& msg){  // 引用参数 msg：可修改外部实参，用于回传结果
        if(user == "admin" && pwd == "123456"){  // 判断用户名和密码是否匹配
            msg = "登录成功\n";  // 直接把结果赋给 msg 引用，同步修改外部实参
        }else{  // 账号或密码不正确时
            msg = "登录失败\n";  // 直接把结果赋给 msg 引用
        }  // if-else 结束
        // user = user +"wahaha";  // 被注释：user 是 const 引用，不能修改
        // pwd = pwd +"wahaha";  // 被注释：pwd 是 const 引用，不能修改

    }  // loginInV5 结束

void get_loginInV4(){  // 定义调用登录函数的示例函数
    std::string user = "admin";  // 初始化用户名
    std::string pwd = "123456";  // 初始化密码
    std::string msg = "";  // 初始化空字符串，用于接收登录结果
    loginInV4(user,pwd,&msg);  // 引用的传参可以直接传变量，但不能传一个具体的值；指针传参需要转地址。调用 V4：msg 取地址传指针，user/pwd 会被改成带 "wahaha"
    std::cout<<user <<" "<< pwd<<"\n";  // 输出修改后的 user 和 pwd（都多了 "wahaha"）
    std::cout<<msg<<"\n"; // 登录成功，输出 msg，此时为 "登录成功\n"

    loginInV5(user,pwd,msg);  // 调用 V5：user/pwd 传值给 const 引用不会被改，msg 用引用直接传
    std::cout<<user <<" "<< pwd<<"\n";  // 再次输出 user 和 pwd（保持不变）
    std::cout<<msg<<"\n";  // 输出 msg，此时为 "登录失败\n"（密码已被 V4 改坏）

}  // get_loginInV4 结束

void day4_newex1(){  // 定义 new/delete 示例函数

    int* p1 = new int(4);  // new 在堆区申请一块 int 内存并初始化为 4（*p1 == 4），把地址交给 p1 保管
    double* p2 = new double(5.0);  // 同理：堆区申请 double 并初始化为 5.0（*p2 == 5.0），p2 拿着这块地址
    // 备注：new/delete 必须成对出现。new 返回的地址是"唯一凭证"，想释放堆内存必须靠这个地址，弄丢就再也找不到。

    p1 = nullptr;  // ⚠️ 错误示范：置空 = 把唯一凭证弄丢，这块堆内存从此没有任何人/代码能找到并 delete -> 内存泄漏
    p2 = nullptr;  // ⚠️ 同上：p2 的堆地址也丢了，第二块内存泄漏
    delete p1;  // delete 空指针是安全的（C++ 标准规定空指针 delete 是空操作），但这一行删的是"空气"，啥也没释放
    delete p2;  // 同上：两块原始堆内存根本没被释放，程序不退出就一直占着，长期运行会越占越多
    // 备注：✅ 正确顺序是"先 delete 后置空"，如：delete p1; p1 = nullptr;——先释放内存，再把指针置空防止悬空（野）指针再次使用。
}  // day4_newex1 结束
// 后面的 delete p1 执行时，p1 已经是 nullptr，"纸条"是空白，编译器按 C++ 标准安全地什么都不做。
// 那块堆内存（存着 4 的那块）就这样永远失联了，到程序结束前一直占着内存不还——这就是内存泄漏.

// 正确顺序永远是"先开箱销毁，再丢钥匙"：
// delete p1;       // 先用钥匙销毁宝箱（释放内存）
// p1 = nullptr;    // 再丢掉钥匙（防悬空指针再次误用)