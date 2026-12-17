#include <iostream>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <climits>
using namespace std;

// ===== 76. 最小覆盖子串 =====
// 返回 s 中涵盖 t 所有字符（含频次）的最小子串；不存在返回 ""。
// 目标：O(|s| + |t|) 时间 / O(字符集) 空间。
// 覆盖定义：窗口内每个字符的个数 >= t 中对应字符的个数。
// 核心：need 统计 t 的要求频次，missing = 还差几种字符没达标。
// 右指针扩到 missing == 0；while (missing == 0) 先记答案，再移出 s[l] 并 ++l。
// 思考：用 need[c] 查一个不在 t 里的字符会发生什么？（默认插入 0 -> 污染）
string minWindow(string s, string t) {
    // TODO：
    // unordered_map<char,int> need; for (char c : t) ++need[c];
    // int missing = need.size();
    // auto add / remove 两个 lambda（用 need.find 判断在不在）
    // l = 0; bestLen = INT_MAX; bestL = 0;
    // for r = 0 .. |s|-1:
    //   add(s[r]);
    //   while (missing == 0) {
    //     if (r - l + 1 < bestLen) { bestLen = r - l + 1; bestL = l; }
    //     remove(s[l++]);
    //   }
    // return bestLen == INT_MAX ? "" : s.substr(bestL, bestLen);
    return "";
}

// ================= 测试代码 =================

void check(string s, string t, string expect) {
    string got = minWindow(s, t);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "s = \"" << s << "\", t = \"" << t << "\""
         << "  expect: \"" << expect << "\"  actual: \"" << got << "\"" << endl;
}

int main() {
    check("ADOBECODEBANC", "ABC", "BANC");
    check("a", "a", "a");
    check("a", "aa", "");
    check("ab", "b", "b");
    check("aaflslflsldkalskaaa", "aaa", "aaa");
    check("acbbaca", "aba", "baca");
    return 0;
}
