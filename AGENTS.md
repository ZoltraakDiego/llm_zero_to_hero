# AGENTS.md — llm_zero2hero

> 给在 VS Code / Codex / Claude Code 里打开这个仓库的 agent 看的入口说明。
> **这个仓库只有代码，Obsidian 笔记在另一个目录**——见第 3 节。

## 1. 这个仓库是什么

- 个人 LLM 学习 + 算法刷题代码仓，跟着 Karpathy Zero to Hero 等课程手搓。
- `micrograd/`、`makemore/`、`src/`：LLM 学习与实验（notebook 为主）。
- `myself/algo/`：LeetCode Hot100 算法练习（C++ 为主，Python 对照）。
- 学习路线与进度：`README.md`（勾选清单，可能滞后于实际）。
- 提交规范：`CLAUDE.md`，格式 `YYYY-MM-DD (模块): 一行摘要`。

## 2. 算法代码在哪

```
myself/algo/C++/
├── day01/ … day07/     # 每天一个文件夹，文件 = 题目注释 + 函数 + 自带 main 的多组用例
└── output/             # 编译产物（.exe 不入库）
```

编译与运行：

```bash
cd E:\llm_zero2hero\myself\algo\C++
g++ -std=c++17 -O2 day07\day07_35_search_insert.cpp -o output\day07_35.exe
output\day07_35.exe
```

每个 `.cpp` 都自带测试 `main()`，跑起来看 `[PASS]` / `[FAIL]`。题目顺序、模板、高危坑、错题记录**不在这个仓库里**，写在 Obsidian 每日笔记中。

## 3. Obsidian 笔记在哪（最重要）

Vault 根目录：`E:\paper\research`

| 要找什么 | 路径 |
|---|---|
| 冲刺总计划 | `04-学习/算法/C++ × Python × LeetCode Hot100 15天冲刺计划.md` |
| 每日学习记录 | `04-学习/算法/Day NN｜日期 主题.md`（如 `Day 07｜2026-12-11 排序二分与堆.md`） |
| 题目个人解法 | `04-学习/算法/题目笔记/` |
| Hot100 题单与状态 | `leetcode/`（`cpp_status` / `python_status` / `plan-day` 字段） |
| 当前看板 | `总览看板.md` |
| 跨对话记忆 | `00-看板/流萤记忆/会话记忆.md`（新会话先读） |
| 论文与研究 | `02-研究/` |
| 课程笔记 | `01-课程/` |
| 项目 | `03-项目/` |

注意事项：

- 笔记用 Obsidian wikilink（`[[...]]`），不是文件路径。
- **同名笔记可能同时存在于 `leetcode/` 和 `题目笔记/`**（例如 33 题），引用时要带路径区分。
- 当前进度以 `leetcode/` 题单的 `cpp_status` / `python_status` 为准，不要以 `README.md` 的勾选为准。
- 用 `rg` 搜索即可，例如：`rg "柱状图" "E:\paper\research\leetcode"`。

## 4. 给 agent 的工作规则

- **算法练习的函数体由本人写。** 可以搭骨架、写测试用例、review 代码、解释思路；不要在未要求时直接给出能通过 LeetCode 的完整实现。
- 改笔记时保留 frontmatter、UTF-8 和既有双链，不要批量重排。
- 需要笔记内容时直接读 vault 路径；不要在代码仓库里复制一份笔记。
- 日期一律取系统真实时间，不要猜。
- 不要提交 `.venv/`、缓存、`myself/algo/C++/output/` 下的 `.exe`。
- 项目笔记在 vault 的 `03-项目/`，代码仓库里不放设计文档。

## 5. 快速定位一道题

题目笔记的命名是「编号. 中文标题」，和每日记录里的链接一致：

```bash
rg --files E:\paper\research\leetcode | rg "^.*\\84\."
rg --files E:\paper\research\04-学习\算法\题目笔记 | rg "二分"
```
