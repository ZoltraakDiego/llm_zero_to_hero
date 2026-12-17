# Day 07 · 排序、二分与堆

笔记本：`E:\paper\research\04-学习\算法\Day 07｜2026-12-11 排序二分与堆.md`

## 今天写什么（按这个顺序）

| # | 文件 | 题 | 上限 |
|---|---|---|---|
| 0 | `day07_binary_search_template.cpp` | 二分模板（两种区间 + lower/upper） | 15 min |
| 1 | `day07_35_search_insert.cpp` | 35 搜索插入位置 | 15 min |
| 2 | `day07_34_search_range.cpp` | 34 第一个和最后一个位置 | 30 min |
| 3 | `day07_33_search_rotated.cpp` | 33 搜索旋转排序数组 | 40 min |
| 4 | `day07_215_kth_largest.cpp` | 215 第 K 个最大元素 | 35 min |
| 5 | `day07_347_top_k_frequent.cpp` | 347 前 K 个高频元素 | 35 min |

超时就先过，把当前代码和卡点记进笔记，别在一道上耗掉整场。

## 编译与运行

```bash
cd E:\llm_zero2hero\myself\algo\C++
g++ -std=c++17 -O2 day07\day07_35_search_insert.cpp -o output\day07_35.exe
output\day07_35.exe
```

六个文件都自带 `main()` 和多组用例，直接跑，看 `[PASS]` / `[FAIL]`。

## 规则

- 函数体自己写，骨架里的 TODO 是思路，不是答案。
- 模板先默写一遍再做题；33 先自己写，卡 20 分钟再看笔记里的提示。
- 215 / 347 与 Day 12 重复，今天做完，Day 12 那两条直接划掉。
