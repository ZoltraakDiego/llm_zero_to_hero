#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// ===== 560. 和为 K 的子数组 =====
// LeetCode 提交：2026-12-01 22:29，93/93，43 ms
// D+1 闭卷：2026-12-02 16:25，93/93，38 ms；账本模型已讲清，标 🟢
int subarraySum(vector<int>& nums, int k) {
    int ans = 0, s = 0;
    unordered_map<int, int> hashmap;
    hashmap[0] = 1;

    for (int i : nums) {
        s += i;
        auto it = hashmap.find(s - k);
        if (it != hashmap.end()) {
            ans += hashmap[s - k];
        }
        hashmap[s]++;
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

void check(vector<int> nums, int k, int expect) {
    vector<int> input = nums;
    int got = subarraySum(input, k);
    bool ok = (got == expect);

    cout << (ok ? "[PASS] " : "[FAIL] ")
         << "nums = " << fmt(nums) << ", k = " << k
         << "  expect: " << expect
         << "  actual: " << got << endl;
}

int main() {
    check({1, 1, 1}, 2, 2);                    // 力扣示例 1
    check({1, 2, 3}, 3, 2);                    // 力扣示例 2
    check({1, -1, 0}, 0, 3);                   // 力扣示例 3（负数 + 零）
    check({3, 4, 7, 2, -3, 1, 4, 2}, 7, 4);    // 力扣示例 4
    check({0, 0, 0}, 0, 6);                    // 全零：k=0 时每个子数组都算
    check({1}, 0, 0);                          // 单元素，无解
    check({-1, 1}, 0, 1);                      // 负数
    check({1, -1, 1, -1}, 0, 4);               // 交替正负
    return 0;
}
