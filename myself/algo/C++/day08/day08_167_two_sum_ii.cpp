#include <iostream>
#include <vector>
using namespace std;

// ===== 167. 两数之和 II - 输入有序数组（热身）=====
// numbers 升序，返回两个数的 1-based 下标 {i, j}（i < j），保证有唯一解。
// 目标：O(n) 时间 / O(1) 空间。有序 -> 相向双指针。
// 思考：sum 太大，说明最大的 numbers[r] 配谁都太大 -> 排除 r；
//       sum 太小，说明最小的 numbers[l] 配谁都太小 -> 排除 l。
// 对比 Day 01 的两数之和：那题无序，所以要哈希表。
vector<int> twoSum(vector<int>& numbers, int target) {
    // TODO：l = 0, r = n - 1
    // while (l < r)：
    //   sum < target -> ++l
    //   sum > target -> --r
    //   相等 -> return {l + 1, r + 1}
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

void check(vector<int> numbers, int target, vector<int> expect) {
    vector<int> input = numbers;
    vector<int> got = twoSum(input, target);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "numbers = " << fmt(numbers) << ", target = " << target
         << "  expect: " << fmt(expect) << "  actual: " << fmt(got) << endl;
}

int main() {
    check({2, 7, 11, 15}, 9, {1, 2});
    check({2, 3, 4}, 6, {1, 3});
    check({-1, 0}, -1, {1, 2});
    check({1, 2, 3, 4, 4, 9, 56, 90}, 8, {4, 5});
    return 0;
}
