#include "classex.h"

// ================================================================
// PersonClass 类的函数实现（.cpp 负责"怎么做"，.h 只负责声明"有什么"）
// :: 表示，类下面的某个成员（作用域限定符）
// ================================================================

// 实现 PersonClass 的公共函数 life()：print 姓名 + "的生活"
void PersonClass::life(){
    std::cout<<name<<"的生活\n";

    // 类中可以访问：即使是被修饰为 private/protected 的成员，
    // 在类的成员函数内部都可以正常访问（private 只是禁止外部/实例化访问）
    私有_子类和实例化都不可操作("私有的");
    受保护_子类可以继承实例化不能("受保护");
    // this指针相当于python中的self，指向当前调用该函数的对象本身
    std::cout<< this->money<<"\n"; // money 是 protected 成员，类内可访问
}

// private 函数实现：只有类内部（或友元）才能调用，外部和子类都不行
void PersonClass::私有_子类和实例化都不可操作(std::string something){
    std::cout<<something<<"\n";
 }

// protected 函数实现：类内可访问，子类可继承，实例化对象不能直接调用
void PersonClass::受保护_子类可以继承实例化不能(std::string something){
    std::cout<<something<<"\n";
 }

// public 函数实现：外部可通过对象调用，如 p1.sport("羽毛球")
void PersonClass::sport(std::string something){
    std::cout<<something<<"\n";
}

// ================================================================
// PersonClassV2 类的函数实现
// ================================================================

// 默认构造函数（无参）：对象创建时自动调用
PersonClassV2::PersonClassV2(){
    std::cout<<"默认构造函数\n";
}

// 有参构造函数：接收姓名和年龄，给私有属性 _name/_age 赋值
PersonClassV2::PersonClassV2(std::string name, double age){
    _name = name;
    _age = age;
    std::cout<<"有参构造函数\n";
}

// 拷贝构造函数：用一个已存在的对象 siglePerson 去初始化一个新对象
// 触发时机：PersonClassV2 p2_4(p2_3); 这种"用对象造对象"的写法
// 注意：这里 _age 被 +1，故意演示"拷贝时可以定制修改"，标准写法应原样拷贝
PersonClassV2::PersonClassV2(PersonClassV2& siglePerson){
    // this 指向新对象（正在被构造的那个）；siglePerson 是传入的旧对象
    // 同类之间可以互相访问各自的 private 成员，所以这里能直读 siglePerson._xxx
    this->_name = siglePerson._name;      // 新对象姓名   <- 抄旧对象姓名
    this->_age = siglePerson._age + 1;    // 新对象年龄   <- 抄旧对象年龄再 +1（演示定制）
    this->_height = siglePerson._height;  // 新对象身高   <- 抄旧对象身高
}

// 公共函数 life()：输出对象的三个私有属性
void PersonClassV2::life(){
    std::cout<<_name <<" "<< _age <<" " <<_height<<"\n";
}

// 析构函数：对象释放时（离开作用域 / delete）自动执行，不能手动调用
PersonClassV2::~PersonClassV2(){
    std::cout<<"对象释放时执行\n";
}



void Base::left(){
    std::cout<<"父类public左边\n";
}

void Base::head(){
    std::cout<<"父类public头\n";
}

void Base::content(){
    std::cout<<"父类public内容\n";
}


void Base::f_words(){
    std::cout<<"父类私有\n";
}

void Base::f_speak(){
    std::cout<<"父类保护\n";
}



// ============ 公共继承 Story 的实现 ============
// Story 是 public 继承：父类 public 成员在子类里仍是 public，都能正常访问

void Story::s_content(){
    this->left();// 继承父类中的 left（父类 public -> 子类仍 public，可调）
    head(); // 继承父类中的 head（this-> 可省略，和上面完全等价）
    content();// 继承 + 重写：这里调用的是 Story 自己重写的 content()
              // 注意！并不是"父类的 content"，结果打印"子类的内容"
    this->f_speak(); // 父类中的 protected -> 子类内部可访问（继承 protected）
}

// 子类自己的私有函数：只能在 Story 内部调用，外部/实例化都点不到
void Story::s_words(){
    std::cout<<"子类私有的words\n";
}

// 子类自己的受保护函数：Story 内部可调，孙子类还能继承，外部实例化点不到
void Story::s_speak(){
    std::cout<<"子类受保护的speak\n";
}

// 重写(override)：与父类 Base::content() 同名同参，覆盖了父类版本
// 实例化 Story 后调 s1.content() 会走这里（输出"子类的内容"）
void Story::content(){
    std::cout<<"子类的内容\n";
}


// ============ 受保护继承 Image 的实现 ============
// 关键理解：在子类方法体内部访问父类成员永远是合法的（类内访问），
// 但继承方式决定了这些成员的"新身份"：Image 里 left/head/content
// 都已经降级为 protected——这一点在"实例化后从外部调用"时才会体现
void Image::i_content(){
    this->left();      // 父类 public 降级为 protected，但方法体内类内访问仍合法
    this->head();      // 同上
    this->content();   // 父类 content（Image 没有重写，所以是真"继承父类"版本）
    this->f_speak();   // 父类 protected -> 类内可调
}

// Image 自己的私有函数：外部点不到
void Image::i_words(){
    std::cout<<"子类私有\n";
}

// Image 自己的受保护函数：Image 内部可调，孙子类可继承，外部点不到
void Image::i_speak(){
    std::cout<<"子类受保护\n";
}


// ============ 私有继承 Cat 的实现 ============
// 最封闭：父类 public/protected 全部降级为 private。类内调用依然合法，
// 但外部实例化 Cat 后一个父类成员都无法访问（编译报错）
void Cat::c_content(){
    this->left();      // 父类 public 降级为 private，但方法体内类内访问仍合法
    this->head();      // 同上
    this->content();   // 父类 content（Cat 没有重写，真"继承父类"版本）
    this->f_speak();   // 父类 protected 也降级为 private -> 类内合法
}

// Cat 自己的私有函数：外部点不到
void Cat::c_words(){
    std::cout<<"子类私有\n";
}

// Cat 自己的受保护函数：只有 Cat 内部和"孙子类"能用，外部点不到
void Cat::c_speak(){
    std::cout<<"子类受保护\n";
}