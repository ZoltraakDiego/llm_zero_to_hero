# Day 08 · 双指针、滑动窗口与前缀和

笔记本：`E:\paper\research\04-学习\算法\Day 08｜2026-12-15 双指针与滑动窗口.md`

## 今天写什么（按这个顺序）

| # | 文件 | 题 | 上限 |
|---|---|---|---|
| 0 | `day08_two_pointers_template.cpp` | 双指针 / 滑动窗口 / 前缀和模板 | 10 min |
| 1 | `day08_167_two_sum_ii.cpp` | 167 两数之和 II（热身） | 5 min |
| 2 | `day08_11_container_with_most_water.cpp` | 11 盛最多水的容器 | 15 min |
| 3 | `day08_3_longest_substring.cpp` | 3 无重复字符的最长子串 | 15 min |
| 4 | `day08_438_find_anagrams.cpp` | 438 找到字符串中所有字母异位词 | 20 min |
| 5 | `day08_15_three_sum.cpp` | 15 三数之和 | 25 min |
| 6 | `day08_42_trapping_rain_water.cpp` | 42 接雨水 | 35 min |
| 7 | `day08_76_min_window_substring.cpp` | 76 最小覆盖子串 | 40 min |

超时就先过，把当前代码和卡点记进笔记，别在一道上耗掉整场。

## 编译与运行

```bash
cd E:\llm_zero2hero\myself\algo\C++
g++ -std=c++17 -O2 day08\day08_11_container_with_most_water.cpp -o output\day08_11.exe
output\day08_11.exe
```

八个文件都自带 `main()` 和多组用例，直接跑，看 `[PASS]` / `[FAIL]`。

## 规则

- 函数体自己写，骨架里的 TODO 是思路，不是答案。
- 模板先默写一遍再做题；每题开始前先在注释里写一句「为什么这个指针可以移动 / 为什么窗口可以缩」。
- 76 卡 25 分钟可以看笔记里的折叠提示，但最后必须交一版自己写的。
- 42 双指针写不出来先写单调栈版（Day 06 的 84 同源），双指针版之后补。
