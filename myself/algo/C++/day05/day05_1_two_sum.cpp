#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
using namespace std;

// ===== 1. 两数之和 =====
// LeetCode 提交：2026-12-01 19:11，66/66，1 ms
vector<int> twoSum(vector<int>& nums, int target) {
    unordered_map<int, int> hashmap;

    for (int i = 0; i < (int)nums.size(); i++) {
        auto it = hashmap.find(target - nums[i]);
        if (it != hashmap.end()) {
            return {i, it->second};
        }
        hashmap[nums[i]] = i;
    }

    return {-1, -1};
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

void check(vector<int> nums, int target, vector<int> expect) {
    vector<int> got = twoSum(nums, target);

    // 题目允许任意顺序，比较前先排一下
    vector<int> g = got, e = expect;
    sort(g.begin(), g.end());
    sort(e.begin(), e.end());
    bool ok = (g == e);

    cout << (ok ? "[PASS] " : "[FAIL] ")
         << "nums = " << fmt(nums) << ", target = " << target
         << "  expect: " << fmt(expect)
         << "  actual: " << fmt(got) << endl;
}

int main() {
    check({2, 7, 11, 15}, 9, {0, 1});
    check({3, 2, 4}, 6, {1, 2});
    check({3, 3}, 6, {0, 1});        // 先查后插的试金石
    check({-3, 4, 3, 90}, 0, {0, 2}); // 负数 + 零
    check({0, 4, 3, 0}, 0, {0, 3});   // 零 + 重复
    return 0;
}
