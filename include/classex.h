/*
  c语言是没有类的。
  c++是有类的：引用类型、类（面向对象编程的鼻祖[成功者])
  
  1. 如何定义一个类
*/
#include <iostream>
// public、private、protected至少要1个
//         类中访问    继承     实例化
// public:  ok         ok         ok
// private: ok         ng         ng
// protect: ok         ok         ng
class PersonClass{
    public:
        // 公共的类型变量或者函数
        // 可以继承。实例化时，可以访问。类中访问
        // 成员属性
        std::string name;
        // AI: 一般说来不在.h中实现某个具体的函数的代码
        void sport(std::string something); //成员函数
        void life();

    private:
        // 私有的。只能在当前类中访问。不能继承，也不参与实例化对象
        std::string bedroom;
        void 私有_子类和实例化都不可操作(std::string something);

    protected:
        // 受保护的。类中可访问。可以被继承。不能被实例化，只能被子类访问
        double money = 10.0;
        void 受保护_子类可以继承实例化不能(std::string something);
};

/*
class pyclass:
    def __init__(): //初始化 构造函数
        pass

c++: 初始化==构造函数
 
1. 构造函数为 public
2. 构造函数的名称必须与类名相同，无返回值

3. 析构函数
   对象释放时要执行的内容。代码的最后
   ~与类名相同();也没有参数
   也不能被调用。是自动执行。

   AI: 构建类的时候 .h 和 .cpp 分开
       构造函数严禁使用拷贝构造函数
       析构函数用于管理堆对象的释放

*/

/*
  PersonClassV2：面向对象实例练习
  一个类中至少有一套 "构造 + 析构"，负责对象的"生"与"死"：
    1. 构造函数：对象创建时自动调用，用于初始化成员属性
    2. 析构函数：对象销毁时自动执行，用于释放堆资源

  构造函数规则：
    1. 构造函数必须是 public
    2. 名称与类名相同，无返回值
    3. 如果类里定义了构造函数，编译器就不再生成默认无参构造函数

  本类演示了 4 种构造函数：
    默认构造 / 有参构造 / 参数化(初始化列表)构造 / 拷贝构造
*/
class PersonClassV2{
    public:
        // 默认构造函数（无参），不写的话编译器会隐式生成一个；一旦自己写了任意构造函数，它就不存在了
        PersonClassV2();

        // 常用：有参构造函数。通过外部传入的值去给私有属性赋值
        PersonClassV2(std::string name, double age);

        // 推荐：参数化构造函数（初始化列表写法）
        // 直接在 : 后面给 _name/_age/_height 初始化
        // 免去在 .cpp 中手动写 "属性 = 参数" 的赋值语句，效率更高
        PersonClassV2(
            std::string name, double age, double height):_name(name),_age(age),_height(height){};

        // 拷贝构造函数（拷贝构造）
        // 用一个已存在的对象去初始化另一个对象
        // 【不推荐使用】容易引发"浅拷贝"导致堆内存重复释放等问题
        PersonClassV2(PersonClassV2& siglePerson); 

        // 析构函数：对象释放时自动执行，不能手动调用、无参数
        // 用于管理堆对象资源的释放（如 delete new 出来的成员）
        ~PersonClassV2();

        // 公共函数：类的对外行为接口，实例化后可调用
        void life();

        // getter：私有属性在类外不能直接读，必须通过公有方法间接读取
        // 只读(不修改)，用 const 修饰更安全；返回引用避免拷贝开销 + 返回 const 防止外部改写
        const std::string& getName() const { return _name; }
        double getAge() const { return _age; }
        double getHeight() const { return _height; }

    private: // private 成员只能在类内部访问，不能继承、不能通过实例化对象访问
        std::string _name;  // 私有属性：姓名
        double _age;        // 私有属性：年龄
        double _height = 177.0;     // 私有属性：身高
};



/*
   父类
     class A{
        public_A:
        protected_A:
        protect_A:
     };
子类   子类

    继承的语法（一句话总结：继承方式 = 决定"从父类拿来的东西，到子类里变成什么身份"）
    // A 占位：public_A 谁都能用 / private_A 只有父类自己能用 / protected_A 父类和后代能用、外人(实例化)不能动

    ------------------------------------------------------------------
    一、公共继承   class Sub1 : public A      （最常用；Python 只有这一种，像 Python 一样，身份基本不变）
        public_A    -> 到子类里还是 public，谁都能用
        protected_A -> 到子类里还是 protected，子类内部能用、外人不能用
        private_A   -> 其实是"继承了但看不见"：东西还占着位置、父类功能也依赖它，但子类和外人一律摸不着（注释里图省事才写成"不能继承"）

        class Sub1 : public A{
            public:
                void eat(){...}      // 子类新增的公开方法：实例化 Sub1 后，外面能调
                // 子类内部想调父类的 public_A、protected_A —— 都可以
            private:
                void eat_p(){...}    // 子类新增的私有方法：外面实例化后点不到，
            protected:
                void eat_d(){...}    // 子类新增的受保护方法：外面同样点不到，孙子类还能接着用
        };

    ------------------------------------------------------------------
    二、私有继承   class Sub1 : private A     （最封闭、最不常用。父类东西全部"家里蹲"，孙子辈彻底断线）
        父类的 public_A、protected_A 统统降级成 private_A：
          - 子类内部：还能正常调（毕竟还是自己家里的东西）
          - 实例化子类：父类任何成员一个都不给碰
          - 孙子类：彻底断线，父类的东西就传不下去了

        class Sub1 : private A{
            public:      // 这里只放子类自己新增的方法
            private:     // 从父类拿来的东西都变成了这种身份（不能实例化调用）
            protected:
        };

    ------------------------------------------------------------------
    三、受保护继承  class Sub1 : protected A  （半封闭。只传给后代，外人永远不许碰）
        父类的 public_A、protected_A 都降级成 protected_A：
          - 子类内部：能用
          - 实例化子类：不能碰（外人禁止）
          - 孙子类：可以继续继承使用（比私有继承多传一代，线上漏一半）

        class Sub1 : protected A{
            public:      // 父类拿来的 public_A 已被降级成 protected，放不进这个"对外公开"区了
            private:     // 子类自己的私有方法区（新加的）
            protected:   // 父类的 public_A、protected_A 降级后都藏在这个区里：外人（实例化）一律不许碰
        };


    
创建类时                   public     private     protected

实例化父类时                ok          ng           ng    

继承时类中(public)          ok          ng           ok   (python只有公共继承)

继承时类中(protected)       ok          ng           ok
                    降级为protected     ng           ok

继承时类中(private)         ok          ng           ok
                    降级为private       ng          降级为private

*/

// AI: 不允许多继承



/*
  继承实战例子（对应上面讲解的三种继承方式）
  Base 是父类，固定内容：
    public:    left/head/content（谁都能用）
    private:   f_words（只有自己家里能用）
    protected: f_speak（自己家里 + 后代能用）
  Story / Image / Cat 三种不同的子类，演示继承方式对权限的影响
*/

// 公共类（父类）
class Base{
    public:
        void left();    // 父类公开成员：谁都能调用
        void head();    // 父类公开成员：谁都能调用
        void content(); // 父类公开成员：谁都能调用（注意下面 Story 会"重写"它）
    private:
        void f_words(); // 父类私有成员：只能 Base 自己内部用，子类和外界都摸不着
    protected:
        void f_speak(); // 父类受保护成员：Base 和后代能用，外界实例化 Base 后不能调
};
// 如果子类的函数名与父类相同，实例化子类时，会调用子类的方法
// 重写(override)：同名同参数，覆盖父类实现（如 Story 的 content()）
// 重载(overload)：同名不同参数，与父类版本共存互不干扰

// 公共继承（权限基本不变：父类 public 仍是 public，protected 仍是 protected）
class Story:public Base{
    public:
        void s_content();  // 子类新增的公开方法
        void content();    // 重写：同名同参，实例化 Story 后调用的是子类版本；
                           // 注意 Story 自己内部调用 content() 时也走子类版本（父类版本被"遮住"）
    private:
        void s_words();    // 子类自己的私有方法：外部点不到，内部可调父类 public/protected
    protected:
        void s_speak();    // 子类自己的受保护方法：外部点不到，孙子类还能用

};

// 受保护继承（父类 public 降级为 protected），private 仍是 private）
// 注意：Image 的方法体（见 .cpp）里还在调父类 left/head/content/f_speak ——
//       类内调用合法；但实例化 Image 后，外界访问父类 3 个 public 成员会编译报错，
//       因为它们已被降级为 protected（只有 Image 内部和"孙子类"还能用）
class Image:protected Base{
    public:
        void i_content();  // 子类公开方法：方法体内调 left/head/content/f_speak 是类内访问，合法
    private:
        void i_words();    // 子类私有方法：外部点不到
    protected:
        void i_speak();    // 子类受保护方法：外部点不到，孙子类还能继承使用
};

// 私有继承（父类 public/protected 全部降级为 private，最封闭）
// 注意：Cat 方法体里仍能调父类成员（类内合法）；但外界实例化 Cat 后，
//       一个父类成员都访问不到，且孙子类再继承也拿不到父类任何内容（彻底断线）
class Cat:private Base{
    public:
        void c_content();  // 子类公开方法：外部唯一能调的门面；内部可调降级后的父类成员
    private:
        void c_words();    // 子类私有方法：外部点不到
    protected:
        void c_speak();    // 子类受保护方法：外部点不到
};