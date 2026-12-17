#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>
#include <utility>
using namespace std;

// ===== Day 08：双指针 / 滑动窗口 / 前缀和 模板 =====
//
// 【一句话】
//   相向双指针：每一步排除不可能的一端。
//   同向双指针：快指针读，慢指针写。
//   滑动窗口：右扩、左缩，窗口里维护一个不变量。
//   前缀和 + 哈希：prefix[r] - prefix[l] == k  <=>  prefix[l] == prefix[r] - k。
//
// 全部自己默写，别抄。测试全过再看笔记。

// --- 1. 相向双指针 ---
// 有序数组 a（升序）中找两个数，和为 target，返回 0-based 下标 {l, r}。
// 找不到返回 {-1, -1}。数据保证至多一组答案（或任意一组）。
// 核心：sum 太大 -> 最大的 a[r] 配谁都太大，--r；sum 太小 -> 最小的 a[l] 配谁都太小，++l。
pair<int, int> twoSumSorted(const vector<int>& a, int target) {
    // TODO：l = 0, r = n - 1；while (l < r) ...
    return {-1, -1};
}

// --- 2. 同向双指针（快慢）---
// 有序数组原地去重，使每个元素只出现一次，返回新长度（26）。
// 只要求前 [0, 返回值) 是去重后的数组。
int removeDuplicates(vector<int>& a) {
    // TODO：slow 指向写位置；fast 扫一遍；a[fast] != a[slow-1] 才写
    return (int)a.size();
}

// --- 3. 固定窗口 ---
// 数组 a 中长度为 k 的连续子数组的最大和。k <= 0 或 k > n 返回 0。
int maxFixedWindowSum(const vector<int>& a, int k) {
    // TODO：先算第一个窗口，再每次进 a[r]、出 a[r-k]
    return 0;
}

// --- 4a. 可变窗口（最短）---
// 正整数数组 nums，找和 >= target 的最短连续子数组长度；不存在返回 0（209）。
int minSubArrayLen(int target, const vector<int>& nums) {
    // TODO：右扩；while (sum >= target) { 更新答案; 移出 nums[l++]; }
    return 0;
}

// --- 4b. 可变窗口（最长）---
// 正整数数组 nums，找和 <= limit 的最长连续子数组长度。
int longestSubArrayAtMost(const vector<int>& nums, int limit) {
    // TODO：右扩；while (sum > limit) 移出 nums[l++]；更新答案
    return 0;
}

// --- 5. 前缀和 + 哈希 ---
// 返回和为 k 的连续子数组个数（560）。nums 可含负数。
int subarraySum(const vector<int>& nums, int k) {
    // TODO：cnt{{0,1}}，sum，查 sum-k 的次数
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

void checkTwoSum(const vector<int>& a, int target, pair<int, int> expect) {
    auto got = twoSumSorted(a, target);
    bool ok = (got == expect);
    // 也接受另一组合法答案（若有多解）：只要下标不同且两数之和为 target
    if (!ok && got.first >= 0 && got.second < (int)a.size() &&
        got.first < got.second && a[got.first] + a[got.second] == target) {
        ok = true;
    }
    cout << (ok ? "[PASS] " : "[FAIL] ")
         << "twoSumSorted(" << fmt(a) << ", " << target << ")"
         << "  expect: {" << expect.first << "," << expect.second << "}"
         << "  actual: {" << got.first << "," << got.second << "}" << endl;
}

void checkDedup(vector<int> a, int expectLen, vector<int> expectPrefix) {
    int got = removeDuplicates(a);
    bool ok = (got == expectLen);
    if (ok) {
        for (int i = 0; i < expectLen; i++) {
            if (a[i] != expectPrefix[i]) { ok = false; break; }
        }
    }
    cout << (ok ? "[PASS] " : "[FAIL] ")
         << "removeDuplicates(" << fmt(a) << ")"
         << "  expect len: " << expectLen << "  actual: " << got << endl;
}

void checkFixed(const vector<int>& a, int k, int expect) {
    int got = maxFixedWindowSum(a, k);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "maxFixedWindowSum(" << fmt(a) << ", " << k << ")"
         << "  expect: " << expect << "  actual: " << got << endl;
}

void checkMinLen(int target, const vector<int>& nums, int expect) {
    int got = minSubArrayLen(target, nums);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "minSubArrayLen(" << target << ", " << fmt(nums) << ")"
         << "  expect: " << expect << "  actual: " << got << endl;
}

void checkLongest(const vector<int>& nums, int limit, int expect) {
    int got = longestSubArrayAtMost(nums, limit);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "longestSubArrayAtMost(" << fmt(nums) << ", " << limit << ")"
         << "  expect: " << expect << "  actual: " << got << endl;
}

void checkSubSum(const vector<int>& nums, int k, int expect) {
    int got = subarraySum(nums, k);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "subarraySum(" << fmt(nums) << ", " << k << ")"
         << "  expect: " << expect << "  actual: " << got << endl;
}

int main() {
    // 1. 相向双指针
    checkTwoSum({2, 7, 11, 15}, 9, {0, 1});
    checkTwoSum({1, 2, 3, 4}, 7, {2, 3});
    checkTwoSum({1, 2}, 5, {-1, -1});
    checkTwoSum({1, 2, 3}, 7, {-1, -1});
    checkTwoSum({}, 1, {-1, -1});

    // 2. 同向双指针
    checkDedup({1, 1, 2}, 2, {1, 2});
    checkDedup({0, 0, 1, 1, 1, 2, 2, 3, 3, 4}, 5, {0, 1, 2, 3, 4});
    checkDedup({1}, 1, {1});
    checkDedup({}, 0, {});
    checkDedup({1, 2}, 2, {1, 2});

    // 3. 固定窗口
    checkFixed({1, 2, 3, 4, 5}, 2, 9);
    checkFixed({1, 1, 1, 1}, 2, 2);
    checkFixed({5}, 1, 5);
    checkFixed({1, 2}, 3, 0);
    checkFixed({2, 3, 4, 1, 5}, 3, 10);

    // 4a. 可变窗口（最短）
    checkMinLen(7, {2, 3, 1, 2, 4, 3}, 2);
    checkMinLen(4, {1, 4, 4}, 1);
    checkMinLen(11, {1, 1, 1, 1, 1, 1, 1, 1}, 0);
    checkMinLen(15, {1, 2, 3, 4, 5}, 5);
    checkMinLen(5, {2, 3, 1, 2}, 2);

    // 4b. 可变窗口（最长）
    checkLongest({3, 1, 2, 1, 1}, 4, 3);
    checkLongest({1, 2, 3}, 3, 2);
    checkLongest({5}, 3, 0);
    checkLongest({}, 5, 0);
    checkLongest({1, 1, 1, 1}, 2, 2);

    // 5. 前缀和 + 哈希
    checkSubSum({1, 1, 1}, 2, 2);
    checkSubSum({1, 2, 3}, 3, 2);
    checkSubSum({1, -1, 0}, 0, 3);
    checkSubSum({-1, -1, 1}, 0, 1);
    checkSubSum({1}, 0, 0);
    checkSubSum({}, 0, 0);

    return 0;
}
