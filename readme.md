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
-        要求整个工程中的语法都是正确的


- gcc c专用编译程序 / g++ 是c++编译程序。工具，两种语言都可以编译

- gdb linux专用调试工具: 编译成功后才能调试。

- cmake是一门编译指令语言。说明如何进行编译整个工程的代码。背后会调gcc/g++
   编译环境的设置。编译过程的控制。

## 在终端中进行手动编译(下载第三方包的时候)
```
mkdir build      # 创建build文件夹，用来存放编译产生的中间文件，不和源码混在一起
cd build         # 进入build目录
cmake ..         # cmake读取上一级目录(..)里的CMakeLists.txt，生成Makefile编译脚本
make             # 根据Makefile，编译源码，生成可执行文件/库
make install     # 你写漏了make，这条把编译好的库/头文件安装到系统目录（如/usr/local）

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


 