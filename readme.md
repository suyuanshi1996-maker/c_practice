## 在AI时代时候还有必要学习编码

- 入门：基本语法， 运行逻辑。 能看出一些基本的错误

自己写一下。

- 没有中级程序员
- 专家级程序员：架构上的判断，业务上的判断

## c/c++和python的不同

- python: 解释型语言. 逐步翻译成c -> 机器码 ->再执行

```test
print("hello")
print(') 语法错误。这一行会导致崩溃

```

- c/c++：编译型语言.  一次性将代码编译成机器码 ->再执行. 运行速度要快很多
- 要求整个工程中的语法都是正确的


- gcc c专用编译程序 / g++ 是c++编译程序。工具，两种语言都可以编译

- gdb linux专用调试工具: 编译成功后才能调试。

- cmake是一门编译指令语言。说明如何进行编译整个工程的代码。背后会调gcc/g++
  编译环境的设置。编译过程的控制。

## 在终端中进行手动编译(下载第三方包的时候)

```
mkdir build
cd build
cmake ..   
make
install 


cmake .. 
根据CMakeLists.txt中的指令，构建编译缓存
如果cmake ..报错，提示和CMakeLists.txt中的内容一起给ai，帮你修改。
ls
CMakeCache.txt 有时候，需要删除这个文件，重新执行cmake ..
如果项目的代码文件进行了比较大的改动，建议删除它

make
编译成二进制可执行文件。

install
安装

```

## AI 写c/c++的时候需要指定版本

 因为ai c的代码，有可能混淆多个版本的语法

## c/c++ 

 - 需要建CMakeLists.txt
 - 整个工程只能有一个main函数,也是惟一的一个入口
 - #include <iostream>  相当于python 中的import
 - // /* */ 注释
 - 代码的层级用{}来表示，以及归属关系
 - ; 表示一条语句的结束
 - std::cout<<"hello world\n";
   print("hello world","hello2")

 ```
   def main():
      pass1
      pass2
      if a:
        pass3
        pass4

   int main(){
      pass1
      pass2
      if(a){
        pass3
        pass4
      }
   }
 ```

 ## c/c++ 头文件和源码文件分离

 include 
 头文件 .h(windows/linux)/.hpp(ios开发)，定义函数
 源文件 .cpp(.c表示是c语言)，实现函数

 include/exhead.h[中介/接口] -> 对应exhead.cpp 的实现[生产者]

 main就可以调用add()[消费者]

------------------------------------------

include/exhead.h[中介/接口] -> 对应exhead.cpp 的实现[生产者]
include/ex_v2.h( v2_func() ) -> ex_v2.cpp(可以去调用add()函数)

main就可以调用add()/v2_func [消费者]


------------------------------------------

应该尽量避免循环调用(.h之间对应的.cpp进行了循环调用)-》要建一个公共的接口(给AI定这个规则)
CMakeLists.txt应该避免加build目录带入编译目录中(给AI定这个规则)

include/exhead.h[中介/接口] -> 对应exhead.cpp 的实现[供应商 调v2_func()]
include/ex_v2.h( v2_func() ) -> ex_v2.cpp(可以去调用add()函数)
 |
main就可以调用add()/v2_func [消费者]

```
father_pro
  project当前目录

代码应该永远处于当前目录[所有工具的默认配置，当前目录都是从father这个层级读取的]

```