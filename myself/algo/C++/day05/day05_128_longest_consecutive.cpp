#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>
using namespace std;

// ===== 128. 最长连续序列 =====
// LeetCode 提交：2026-12-01 19:45，85/85，99 ms
// D+1 闭卷：2026-12-02 16:12，85/85，102 ms；口头讲清均摊 O(n)，标 🟢
// 注意：contains 是 C++20，本地编译要 -std=c++20（LeetCode 默认 C++20）
int longestConsecutive(vector<int>& nums) {
    unordered_set<int> hashmap(nums.begin(), nums.end());
    int ans = 0;

    for (int x : hashmap) {
        if (hashmap.contains(x - 1)) {
            continue;
        }

        int y = x;
        while (hashmap.contains(y)) {
            y++;
        }
        ans = max(y - x, ans);
    }

    return ans;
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

void check(vector<int> nums, int expect) {
    vector<int> input = nums;
    int got = longestConsecutive(input);
    bool ok = (got == expect);

    cout << (ok ? "[PASS] " : "[FAIL] ")
         << "nums = " << fmt(nums)
         << "  expect: " << expect
         << "  actual: " << got << endl;
}

int main() {
    check({}, 0);                                  // 空数组
    check({5}, 1);                                 // 单元素
    check({100, 4, 200, 1, 3, 2}, 4);              // 力扣示例 1
    check({0, 3, 7, 2, 5, 8, 4, 6, 0, 1}, 9);      // 力扣示例 2（含重复）
    check({1, 2, 0, 1}, 3);                        // 力扣示例 3
    check({1, 2, 3, 4, 5}, 5);                     // 最坏情况：整段连续
    check({9, 1, 4, 7, 3, -1, 0, 5, 8, -1, 6}, 7); // 负数 + 重复
    check({-1000000000, 0, 1000000000}, 1);        // 大间隔
    return 0;
}
