#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ===== 42. 接雨水 =====
// 每个位置 i 的水量 = max(0, min(左边最高, 右边最高) - height[i])。
// 目标：双指针 O(n) 时间 / O(1) 空间（单调栈 O(n) 空间是另一解）。
// 核心：leftMax 是 [0, l] 最高，rightMax 是 [r, n-1] 最高。
// 当 leftMax < rightMax 时，位置 l 的右侧最高至少是 rightMax，
// 所以 l 的上限就是 leftMax，可以立刻结算并 ++l；反之结算 r 并 --r。
// 思考：先 max 再减，顺序反了会怎样？每次循环能同时动两边吗？
int trap(vector<int>& height) {
    // TODO：l = 0, r = n - 1, lmax = 0, rmax = 0, ans = 0
    // while (l < r)：
    //   lmax = max(lmax, height[l]);
    //   rmax = max(rmax, height[r]);
    //   if (lmax < rmax) { ans += lmax - height[l]; ++l; }
    //   else             { ans += rmax - height[r]; --r; }
    return 0;
}

// 双指针写不出来时，先写这版单调栈（Day 06 的 84 同源）
int trapStack(vector<int>& height) {
    // TODO：维护一个递减栈（存下标）
    // 遇到比栈顶高的柱子：弹栈顶，横向接水
    return 0;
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

void check(const string& name, int (*fn)(vector<int>&), vector<int> height, int expect) {
    vector<int> input = height;
    int got = fn(input);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << name << "(" << fmt(height) << ")"
         << "  expect: " << expect << "  actual: " << got << endl;
}

int main() {
    check("trap", trap, {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}, 6);
    check("trap", trap, {4, 2, 0, 3, 2, 5}, 9);
    check("trap", trap, {1, 2, 3}, 0);
    check("trap", trap, {3, 2, 1}, 0);
    check("trap", trap, {}, 0);
    check("trap", trap, {5}, 0);
    check("trap", trap, {2, 0, 2}, 2);

    check("trapStack", trapStack, {0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1}, 6);
    check("trapStack", trapStack, {4, 2, 0, 3, 2, 5}, 9);
    check("trapStack", trapStack, {1, 2, 3}, 0);
    check("trapStack", trapStack, {3, 2, 1}, 0);
    return 0;
}
