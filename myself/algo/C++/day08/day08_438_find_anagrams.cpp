#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// ===== 438. 找到字符串中所有字母异位词 =====
// 返回 s 中所有 p 的异位词子串的起始下标。顺序不限。
// 目标：O(n) 或 O(26n) 时间 / O(1) 额外空间。
// 固定窗口：窗口长度固定为 m = p.size()，窗口内 26 个字母频次与 p 完全相同。
// 思考：从 r = m 起，进 s[r]、出 s[r - m]，下标别差一。
vector<int> findAnagrams(string s, string p) {
    // TODO：s.size() < p.size() 返回 {}
    // cntS[26] / cntP[26]，先装第一个窗口
    // 比较（逐 26 或维护 diff 种数），相等就记录 0
    // for r = m .. n-1：进 s[r]，出 s[r-m]，比较，相等记录 r - m + 1
    return {};
}

// ================= 测试代码 =================

string fmt(const vector<int>& v) {
    string s = "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i) s += ",";
        s += to_string(v[i]);
    }
    return s + "]";
}

void check(string s, string p, vector<int> expect) {
    vector<int> got = findAnagrams(s, p);
    sort(got.begin(), got.end());
    sort(expect.begin(), expect.end());
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "s = \"" << s << "\", p = \"" << p << "\""
         << "  expect: " << fmt(expect) << "  actual: " << fmt(got) << endl;
}

int main() {
    check("cbaebabacd", "abc", {0, 6});
    check("abab", "ab", {0, 1, 2});
    check("a", "ab", {});
    check("aa", "aa", {0});
    check("baa", "aa", {1});
    return 0;
}
