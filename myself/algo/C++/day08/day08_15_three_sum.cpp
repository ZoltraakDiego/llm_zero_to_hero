#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ===== 15. 三数之和 =====
// 返回所有和为 0 且下标互不相同的三元组，三元组不能重复。顺序不限。
// 目标：O(n^2) 时间 / O(1) 额外空间（不计排序）。
// 思路：排序 -> 固定 nums[i] -> 内层用相向双指针找 nums[l] + nums[r] = -nums[i]。
// 三处去重：i 去重、l 去重、r 去重。漏一处就会出重复三元组。
// 思考：nums[i] > 0 时能直接 break 吗？为什么？
vector<vector<int>> threeSum(vector<int>& nums) {
    // TODO：
    // sort(nums.begin(), nums.end());
    // for i = 0 .. n-3:
    //   if (i > 0 && nums[i] == nums[i-1]) continue;
    //   if (nums[i] > 0) break;
    //   l = i + 1, r = n - 1;
    //   while (l < r)：
    //     sum < 0 -> ++l
    //     sum > 0 -> --r
    //     sum == 0 -> 记录 {nums[i], nums[l], nums[r]}，跳 l/r 重复后 ++l, --r
    return {};
}

// ================= 测试代码 =================

string fmt(const vector<vector<int>>& vv) {
    string s = "[";
    for (int i = 0; i < (int)vv.size(); i++) {
        if (i) s += ",";
        s += "[";
        for (int j = 0; j < (int)vv[i].size(); j++) {
            if (j) s += ",";
            s += to_string(vv[i][j]);
        }
        s += "]";
    }
    return s + "]";
}

// 把每个三元组内部排序、再把整个列表排序，忽略顺序差异
vector<vector<int>> canonical(vector<vector<int>> vv) {
    for (auto& t : vv) sort(t.begin(), t.end());
    sort(vv.begin(), vv.end());
    return vv;
}

void check(vector<int> nums, vector<vector<int>> expect) {
    vector<int> input = nums;
    auto got = threeSum(input);
    cout << (canonical(got) == canonical(expect) ? "[PASS] " : "[FAIL] ")
         << "nums = " << fmt({nums})
         << "  expect: " << fmt(canonical(expect))
         << "  actual: " << fmt(canonical(got)) << endl;
}

int main() {
    check({-1, 0, 1, 2, -1, -4}, {{-1, -1, 2}, {-1, 0, 1}});
    check({0, 1, 1}, {});
    check({0, 0, 0}, {{0, 0, 0}});
    check({0, 0, 0, 0}, {{0, 0, 0}});
    check({-2, 0, 1, 1, 2}, {{-2, 0, 2}, {-2, 1, 1}});
    return 0;
}
