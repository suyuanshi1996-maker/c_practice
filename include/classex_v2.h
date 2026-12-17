#include <iostream>                  // 引入标准输入输出流：提供控制台的 cout 输出
#include <vector>                    // 引入动态数组容器 vector：提供可变长数组类型
/*

 虚函数、纯虚函数

 虚函数：子类继承时，可以不重用。子类可以重写，也可以不重写。
 纯虚函数：子类继承时，必须重写。只申明，不实现。

*/

class BasePage {                     // 页面基类：统一定义页面生命周期各环节的公共接口
    public:
        // 这是一个虚函数
        virtual void head();         // 页头虚函数：子类可重写，也可沿用父类默认实现
        // 这是一个纯虚函数
        virtual void content() = 0;  // 页内容纯虚函数：只声明不实现，子类必须重写
        //  这是一个虚函数
        virtual void bottom();       // 页脚虚函数：子类可重写，也可沿用父类默认实现
        std::string name = "";       // 页面名称成员：记录当前页面标题字符串
};

class JavaPage : public BasePage {   // Java 教学页：公有继承 BasePage 基类
    public:
        // 实现逻辑在子类中
        // 实现对父类纯虚函数进行重写
        void content() override ;    // 重写纯虚函数 content：提供 Java 版页面内容
        // 对虚函数进行重写
        void head() override;        // 重写虚函数 head：提供 Java 版页头
};

class PythonPage : public BasePage { // Python 教学页：公有继承 BasePage 基类
    public:
        // 实现逻辑在子类中
        // 实现对父类纯虚函数进行重写
        void content() override ;    // 重写纯虚函数 content：提供 Python 版页面内容
};

void pageExample1();                 // 示例1声明：演示子类对象直接调用重写/继承的虚函数

// 多态的接口
// 如果是多态。父类服务，就只能定义为一个纯虚函数
void polymorphicDispatch(BasePage& page);  // 多态接口声明：入参为基类引用，运行期分发到子类重写实现

void pageExample2();                 // 示例2声明：演示多态接口传入 JavaPage
void pageExample3();                 // 示例3声明：演示多态接口传入 PythonPage 并测试模板


/*

      洗脚城

客户 -> 前台   -> 找技师
              -> 应聘
              -> 找麻烦

多态：通过一个接口，父类可以去调各个子类中的服务。


定义时：接口（父类& 对象)

接口(子类对象) ->子类的函数

原因：因为有一个虚函数表（虚函数的指针），用来维护子对象与父对象之间的映射关系


*/


// 模板函数
/*
  int add(int a, int b);
  double add(double a, double b);

  模板函数，可以实现任意数据类型传递，不再需要指明类型
  
  // 传参时，赋值确定数据类型

  T add(T a, T b);
  add(1,1);// T int
  add(3.14, 3.14); T double


*/
template <typename T>                 // 模板声明：T 为泛型占位符，由调用处自动推导
T myMax(T a, T b) {                   // 模板函数：返回两个同类型值中的较大者
    return (a > b) ? a : b; // a if a> b else b 三目运算符
}

/*
模板类

*/
template <typename T>                 // 模板声明：标明下方 Box 是一个模板类
class Box {                           // 模板类：可存放任意数据类型的"盒子"容器
public:
    Box(T value) : value_(value) {}   // 构造函数：初始化列表直接把入参写入私有成员 value_
    void set(const T& v) { value_ = v; }  // 设置器：把新值 v 存入 value_，const 表只读入参
    T get() const { return value_; }      // 获取器：返回当前存储值，const 表示不修改对象
    void print() const {                  // 打印器：把盒子内容输出到控制台
        std::cout << "Box contains: "     // 输出固定提示前缀字符串
        << value_ << std::endl;           // 拼接输出实际存储的值并换行刷新
    }
private:
    T value_;                         // 私有存储成员：实际保存的泛型数据
};
// <object>就代表此类是一个模板类
// 可以放任意数据类型
int templateDemo();                   // 模板类演示函数声明：展示 Box 存放多种数据类型

/*

第三方包的依赖：
1. 自己写的包
    将自己的代码打包成.so文件或者.a文件
    把.cpp代码编译成一个文件，这个文件可供第三方调用里面的函数。
        提供.h/.hpp头文件（声明）
        提供.so/.a的文件（二进制转换，对调用方是看不见实现逻辑的）
    
    交付物：模型、.so/.a文件（接口api)、训练数据、实验过程、文档

    1. 是什么东西
    .so 动态库(常用)：程序运行时才加载，加载时申请内存映射，多个程序可共享同一份代码。
    .a 静态库（嵌入式常用)：编译链接时就把库代码复制进可执行文件，运行时不再单独加载，也不单独申请库内存。

    2. 自己怎么造
       1. 在.h/.hpp中申明函数
       2. 在对应的.cpp中实现代码
       3. CMakeLists.txt中
            add_library(库名 SHARED ${SOURCE_FILES}) 动态库
            add_library(库名 STATIC ${SOURCE_FILES}) 静态库

            如果此时使用编译为.so/.a文件，就不能再使用vscode中的debug/run
            需要使用手动编译
            cd build
            cmake ..
            make 

        4. 用自己写好的.so和.a文件
            my_pack
                lib
                ....so
                ....a
                include
                ....h

        5. 在CMakeLists.txt中写引用当前这个.so文件的编译指令
            AI指令：需要在cmakelists中增加引用圈起来的.so文件

            编译时：需要在此文件中配置.so文件的include和lib地址，以及文件的名称

            运行时：还需要找到.so文件在那里（只要.so)

            // 在任何.cpp和.h中，导入引.so文件的.h
            #include "helloadd/include/hello.h"
            // 可以调用.so文件中的类或者函数


    3. 如何用人家的
        1. 系统库
        sudo apt update
        sudo apt install libopencv-dev

        /usr/lib

        引用系统库中的第三方包

        AI: 在这里引用系统库中的opencv包

        find_package(OpenCV REQUIRED)

        需要特别注意：打包运行时，需要依赖.so(第三方的)，也有可能是系统库


        2. 与自己写的类似
    


2. 下载人家写好的
    所有代码都写在.h中
        nlohmann 是c++中json库
    
*/