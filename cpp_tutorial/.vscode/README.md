# VS Code 配置说明

| 文件 | 作用 |
|---|---|
| `tasks.json` | 定义编译任务：`cpp: 编译当前文件(调试版)` 把当前 .cpp 编到 `.bin/`，带 `-g -O0` 方便断点 |
| `launch.json` | 定义按 F5 时怎么启动 gdb：先跑 preLaunchTask 编译，再用 gdb 加载 `.bin/<文件名>` |
| `c_cpp_properties.json` | 告诉 C/C++ 扩展：标准是 c++20、编译器在 /usr/bin/g++、头文件搜索路径 |

## 怎么用
1. 用 VS Code 远程连接打开 `~/c_practice/cpp_tutorial`
2. 打开任意 `.cpp`（比如 `07_class/01_class_basics.cpp`）
3. 左侧点"运行和调试"→ 选 `调试当前 C++ 文件 (gdb)` → F5
4. 想加断点：行号左边点一下红点，程序会停在那里

## 前置条件
```bash
sudo apt install -y gdb          # 没有 gdb 就调不起来
code --install-extension ms-vscode.cpptools   # 或在扩展市场搜 C/C++
```

## 常见问题
- **F5 提示 `program does not exist`**：preLaunchTask 没跑成功。看"终端"面板的编译输出，通常是代码有语法错误。
- **断点变成灰色空心圈**：程序编译时没带 `-g`，或断点所在文件不是当前编译的那个文件。
- **中文乱码**：终端编码问题，`export LANG=C.UTF-8` 后重开终端。