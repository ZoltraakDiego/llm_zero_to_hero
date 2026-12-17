#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// ===== 3. 无重复字符的最长子串 =====
// 返回不含重复字符的最长子串长度。
// 目标：O(n) 时间 / O(字符集) 空间。
// 窗口不变量：窗口 [l, r] 内没有重复字符。
// 思考：s[r] 加入后如果重复了，l 要跳到哪？为什么可以直接跳？
// 做法 A：int last[128] 记录上次出现下标（初值 -1）
//         if (last[c] >= l) l = last[c] + 1; last[c] = r;
// 做法 B：int cnt[128] + while (cnt[c] > 1) --cnt[s[l++]];
int lengthOfLongestSubstring(string s) {
    // TODO：右指针扩张，不合法时收缩左指针，收缩后更新 ans
    return 0;
}

// ================= 测试代码 =================

void check(const string& s, int expect) {
    int got = lengthOfLongestSubstring(s);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "s = \"" << s << "\""
         << "  expect: " << expect << "  actual: " << got << endl;
}

int main() {
    check("abcabcbb", 3);
    check("bbbbb", 1);
    check("pwwkew", 3);
    check("", 0);
    check("dvdf", 3);
    check("abba", 2);
    check(" ", 1);
    check("au", 2);
    return 0;
}
