# coderecord

个人 C/C++ 学习代码与嵌入式面试八股学习笔记仓库。

## 目录结构

~~~text
coderecord/
├── docs/embedded-interview/   # 嵌入式八股学习笔记（按 PDF 原题号分章维护）
└── July/                      # 早期 C++ 模板与 STL 基础练习代码
    ├── heads/                 # 类模板分文件编写头文件
    └── sources/               # 类模板分文件编写源文件
~~~

## 嵌入式八股学习笔记

依据《【嵌入式八股-赛博二哈】精华版 v1.3》按原题号整理，详见 [学习记录目录](docs/embedded-interview/README.md)：

| 章节 | 题号范围 | 当前进度 | 文档 |
|---|---|---|---|
| 01. 基础 | 第 01—20 题 | 全部学习并整理完成（第 10 题已收录 `atoi`，`atof` 代码按需补录） | [语言篇-基础.md](docs/embedded-interview/语言篇-基础.md) |
| 02. 内存分配 | 第 21—33 题 | 全部整理完成（含追问） | [语言篇-内存分配.md](docs/embedded-interview/语言篇-内存分配.md) |
| 03. 指针 | 第 34—50 题 | 全部整理完成（含追问与手撕 `SharedPtr`） | [语言篇-指针.md](docs/embedded-interview/语言篇-指针.md) |
| 04. C++ | 第 51—71 题 | 全部学习并整理完成（含追问） | [语言篇-C++.md](docs/embedded-interview/语言篇-C++.md) |
| 硬件相关 — ARM体系与架构 | 第 72—84 题 | 已整理（含追问） | [硬件相关-ARM体系与架构.md](docs/embedded-interview/硬件相关-ARM体系与架构.md) |
| 硬件相关 — 常见接口与协议 | 第 91 题 | 已整理 | [硬件相关-常见接口与协议.md](docs/embedded-interview/硬件相关-常见接口与协议.md) |
| 计算机基础 — 计算机组成原理 | 第 92—99 题 | 已整理（含追问） | [计算机基础-计算机组成原理.md](docs/embedded-interview/计算机基础-计算机组成原理.md) |
| 计算机基础 — 操作系统 | 第 100—104 题 | 已整理（含追问） | [计算机基础-操作系统.md](docs/embedded-interview/计算机基础-操作系统.md) |
| 其他 | 暂存内容 | 虚函数与纯虚函数 | [其他已讨论内容.md](docs/embedded-interview/其他已讨论内容.md) |

语言篇第01—71题已全部完成；硬件篇已整理第72—84题和第91题。第85—90题（MCU、FreeRTOS）已跳过。计算机组成原理第92—99题已整理完成；操作系统第100—104题已整理（含追问及自测参考答案）。下一题为第105题「内核线程和用户线程的区别」。

## C++ 练习代码（`July/`）

包含 C++ 函数模板、类模板（继承、友元、分文件编写）以及 STL `string` / `vector` 的基础练习源码。编译产物已通过 `.gitignore` 排除，不再入库。
