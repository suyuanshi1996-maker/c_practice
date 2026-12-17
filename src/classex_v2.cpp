#include "classex_v2.h"               // 引入头文件：拿到 BasePage 等类声明与 Box 模板定义

void BasePage::head(){                // 基类页头默认实现（JavaPage 已重写，PythonPage 沿用）
    std::cout<<"父类的实现head\n";    // 输出基类默认的页头文字
}

void BasePage::bottom(){              // 基类页脚默认实现（两个子类均未重写，都沿用此实现）
    std::cout<<"父类的实现bottom\n";  // 输出基类默认的页脚文字
}

void JavaPage::content(){             // JavaPage 对纯虚函数 content 的重写实现
    std::cout<<"java重写content\n";   // 输出 Java 版页面内容文字
}

void JavaPage::head(){                // JavaPage 对虚函数 head 的重写实现
    std::cout<<"java重写head\n";      // 输出 Java 版页头文字
}

void PythonPage::content(){           // PythonPage 对纯虚函数 content 的重写实现
    std::cout<<"python重写content\n"; // 输出 Python 版页面内容文字
}

// 母类
void pageExample1(){                  // 示例1：子类对象直接调用方法，验证重写与继承的差异性
    JavaPage javaPage;                // 栈区创建 Java 页面对象
    javaPage.head();                  // 调用重写后的 head（输出 Java 版）
    javaPage.content();               // 调用必须重写的 content（输出 Java 版）
    javaPage.bottom();                // 未重写 bottom，调用基类的默认实现
    PythonPage pythonPage;            // 栈区创建 Python 页面对象
    pythonPage.content();             // 调用必须重写的 content（输出 Python 版）
    pythonPage.head();                // 未重写 head，调用基类的默认实现
    pythonPage.bottom();              // 未重写 bottom，调用基类的默认实现
}
// 实现了一个接口。
// BasePage是一个工程接口，传不同的子类服务
// content就会去调用不同的能力
void polymorphicDispatch(BasePage& page){  // 多态接口实现：入参为基类引用，不关心具体子类
    page.content();                   // 运行期按实际传入的子类类型，分发到其重写的函数
}

void pageExample2(){                  // 示例2：演示多态接口分发到 JavaPage
    JavaPage javaPage;                // 创建 Java 页面对象
    polymorphicDispatch(javaPage);    // 基类引用指向子类对象，触发多态调用
}
void pageExample3(){                  // 示例3：演示多态接口分发到 PythonPage，并顺带测试模板
    PythonPage pythonPage;            // 创建 Python 页面对象
    polymorphicDispatch(pythonPage);  // 基类引用指向子类对象，触发多态调用
    std::cout<<myMax(3,4)<<"\n";      // 模板实例化 T=int：求得较大值 4 并输出
    std::cout<<myMax(3.5,1.2)<<"\n";  // 模板实例化 T=double：求得较大值 3.5 并输出
}

int templateDemo() {                  // 模板类 Box 的演示函数：验证同一泛型类装不同数据类型
    Box<int>         intBox(42);      // T=int：构造一个存整数 42 的盒子
    Box<double>      doubleBox(3.14); // T=double：构造一个存浮点数 3.14 的盒子
    Box<std::string> stringBox("hello"); // T=std::string：构造一个存字符串 hello 的盒子
    intBox.print();                   // 打印整数盒子的内容
    doubleBox.print();                // 打印浮点盒子的内容
    stringBox.print();                // 打印字符串盒子的内容
    intBox.set(100);                  // 设置器：把盒子内的整数改为 100
    std::cout << intBox.get() << std::endl;  // 读取更新后的值并输出，验证设置器生效
    std::vector<int> intVector;       // 整型一维动态数组，元素长度可自动增长
    std::vector<std::vector<int>> matrix;  // vector 嵌套 vector：构成二维数组/矩阵
    return 0;                         // 返回 0：标志演示正常结束
}