# C++ 学习代码（VS Code 版）

从入门到进阶共 9 个模块、48 份短小示例，每份只保留一份、均可独立编译运行与调试。源码统一 UTF-8（无 BOM）。

## 目录结构与学习顺序

```text
C++/
├── .vscode/                    # 运行与调试配置
├── README.md
├── 1.基础语法/                 # 入门：注释命名 → 转义 → 数据类型 → 常量 → 运算符 → 分支 → 循环
├── 2.数组与字符串/             # 一维/二维数组、数组名与内存、C 风格字符串
├── 3.函数/                     # 声明与形参、默认/占位参数、重载、递归
├── 4.指针与引用/               # 指针、const 修饰指针、引用与传参、冒泡排序、函数指针
├── 5.类与对象/                 # 封装、构造析构、初始化列表、深浅拷贝、静态成员、this、运算符重载
├── 6.继承与多态/               # 继承语法、构造析构顺序、同名成员、虚函数、纯虚与虚析构
├── 7.模板与STL/                # 函数/类模板、string、vector、map、常用算法
├── 8.内存管理与现代C++/        # new/delete、智能指针、auto 与范围 for、lambda
└── 9.文件与异常/               # 文件读写、异常处理
```

各模块文件清单（均按 `1.` `2.` 顺序学习）：

| 模块 | 文件 |
| --- | --- |
| 1.基础语法 | `1.注释与标识符命名规则.cpp`、`2.转义字符.cpp`、`3.数据类型与输入.cpp`、`4.常量与sizeof.cpp`、`5.运算符与表达式.cpp`、`6.分支语句.cpp`、`7.循环语句.cpp` |
| 2.数组与字符串 | `1.一维数组的定义.cpp`、`2.一维数组名与内存.cpp`、`3.二维数组的定义.cpp`、`4.字符数组与C风格字符串.cpp` |
| 3.函数 | `1.函数声明与形参.cpp`、`2.默认参数与占位参数.cpp`、`3.函数重载.cpp`、`4.递归函数.cpp` |
| 4.指针与引用 | `1.指针基础.cpp`、`2.const修饰指针.cpp`、`3.引用的基本使用.cpp`、`4.引用做函数参数.cpp`、`5.指针与数组_冒泡排序.cpp`、`6.常量引用const.cpp`、`7.函数指针.cpp` |
| 5.类与对象 | `1.封装与访问权限.cpp`、`2.构造函数与析构函数.cpp`、`3.构造函数的分类及调用.cpp`、`4.构造函数的调用时机.cpp`、`5.构造初始化列表.cpp`、`6.拷贝构造与深浅拷贝.cpp`、`7.静态成员.cpp`、`8.this指针与常函数.cpp`、`9.运算符重载.cpp` |
| 6.继承与多态 | `1.继承的基本语法.cpp`、`2.继承中的构造与析构顺序.cpp`、`3.继承中的同名成员.cpp`、`4.多态与虚函数.cpp`、`5.纯虚函数与虚析构.cpp` |
| 7.模板与STL | `1.函数模板.cpp`、`2.类模板.cpp`、`3.STL_string.cpp`、`4.STL_vector.cpp`、`5.STL_map.cpp`、`6.STL常用算法.cpp` |
| 8.内存管理与现代C++ | `1.new与delete.cpp`、`2.智能指针.cpp`、`3.auto与范围for.cpp`、`4.lambda表达式.cpp` |
| 9.文件与异常 | `1.文件读写.cpp`、`2.异常的基本使用.cpp` |

## 运行与调试

用 VS Code 打开本文件夹，打开任意 `.cpp` 文件：

| 操作 | 方式 | 说明 |
| --- | --- | --- |
| 编译并运行 | `Ctrl + Shift + B` | 在集成终端运行，**支持 `cin` 输入**，推荐日常使用 |
| 调试 | 按 `F5` | 自动先编译再启动 gdb；弹出独立控制台窗口，**支持输入**，可打断点（`F9`）单步调试 |

运行后在同目录生成同名 `.exe`，不需要可手动删除。调试时请先打开想调试的那份 `.cpp` 再按 `F5`。

需要键盘输入的只有 `1.基础语法/3.数据类型与输入.cpp`：`cin` 要求每个值单独一行输入，布尔值请输 `0` 或 `1`（输 `true` 会读出 `0`），字符串遇到空格结束。`9.文件与异常/1.文件读写.cpp` 会在当前目录临时生成并自动删除 `demo.txt`。

## 环境配置（首次使用）

1. 安装 VS Code 扩展：**C/C++**（`ms-vscode.cpptools`）。
2. 安装 MinGW-w64 并把 `bin` 加入系统 `Path`。本机已装好：`E:\VScode\program\MinGW\bin`（g++ 13.1.0 / gdb）。换电脑后验证：

```bash
g++ --version
gdb --version
```

3. 若 MinGW 路径不同，改两处：`.vscode/settings.json` 的 `C_Cpp.default.compilerPath` 和 `.vscode/launch.json` 的 `miDebuggerPath`。

编译命令（配置已写好，一般无需手动输入）：

```bash
chcp 65001
g++ -std=c++17 -g -static-libgcc -static-libstdc++ -fexec-charset=UTF-8 文件名.cpp -o 程序名.exe
```

- `-std=c++17`：本仓库统一使用 C++17（`STL_map.cpp` 的结构化绑定等特性需要）
- `-g`：调试必需；`-static-libgcc -static-libstdc++`：打包运行库，避免缺 DLL 或启动崩溃
- `-fexec-charset=UTF-8` 让中文输出与 UTF-8 源码一致；`Ctrl + Shift + B` 已自动执行 `chcp 65001`
- `F5` 弹出的独立调试控制台默认是 GBK，因此「仅编译」任务使用 `-fexec-charset=GBK`

## 常见问题

| 现象 | 原因与解决 |
| --- | --- |
| `'g++' 不是内部或外部命令` | MinGW 的 `bin` 没加进 `Path`，或改完后没重启 VS Code |
| `#include <iostream>` 报红线 | 检查 `settings.json` 里 `compilerPath`；执行 `Ctrl+Shift+P` → `C/C++: Reset IntelliSense Database` |
| `undefined reference to 'main'` | 每份代码必须有且只有一个未被注释的 `int main()` |
| `cin` 输不进去 / 运行后直接退出 | 用 `Ctrl + Shift + B` 或 `F5`，不要用 Code Runner 的只读「输出」面板；调试会弹出独立控制台供输入 |
| 中文输出乱码，或 `Illegal byte sequence` | 源码保持 UTF-8（右下角显示 `UTF-8`）；手动在 cmd 运行时先执行 `chcp 65001` |
| 程序一启动就崩溃 / 找不到 `libstdc++-6.dll` | 编译参数缺少 `-static-libgcc -static-libstdc++`，按上面命令补上 |
| `结构化绑定` / `make_unique` 报未定义 | 未启用 C++17；按上面命令加 `-std=c++17` |
| `stray '\243' in program` 等语法错 | 把中文逗号、分号、括号、引号改回英文半角；字符串内容里写中文没问题 |
| `swap` 报重载歧义 | 自定义 `swap` 与 `std::swap` 冲突；用 `using std::cout;` 代替 `using namespace std;`，或给函数改名 |
| 多态对象删除时资源未释放 | 基类析构函数必须写 `virtual ~Base()`；多态传参必须用基类指针/引用，避免对象切片 |
| 编译有 `unused variable` 警告 | 只是提示变量暂未使用（部分示例故意演示多种写法），不影响编译运行 |

## 用 GitHub 管理代码

完整的从零配置、界面操作、命令速查与报错排查见 [VSCode连接Git与GitHub教程.md](VSCode连接Git与GitHub教程.md)。

本机已配置好：Git 身份（`createne` / `3385670387@qq.com`）、SSH 密钥 `C:\Users\Lenovo\.ssh\id_ed25519`、`.gitignore` 和首次本地提交。

首次连接（只做一次）：

1. 在 GitHub → 头像 `Settings` → `SSH and GPG keys` → `New SSH key`，粘贴 `id_ed25519.pub` 的公钥内容
2. 在 PowerShell 执行 `ssh -T git@github.com`，首次询问时输入 `yes`，出现 `Hi createne!` 即连通
3. 在 GitHub 新建一个**空仓库**（不要勾选 README / LICENSE），然后在本文件夹执行：

```powershell
git remote add origin git@github.com:createne/仓库名.git
git push -u origin main
```

之后日常操作可直接用 VS Code 左侧「源代码管理」(`Ctrl+Shift+G`)，或敲命令：

| 目的 | 命令 | 界面操作 |
| --- | --- | --- |
| 保存改动到本地 | `git add .` 然后 `git commit -m "说明"` | 点 `+` 暂存 → 填说明 → 点「提交已暂存的更改」 |
| 上传到 GitHub | `git push` | 点「同步更改」 |
| 拉取远端改动 | `git pull` | 点「同步更改」 |
| 看提交历史 | `git log --oneline` | 源代码管理 →「提交」视图 |

注意：提交时点「提交已暂存的更改」，不要点下拉菜单里的「修正上一次提交（Amend）」，否则在尚无提交记录时会报 `You have nothing to amend`。
