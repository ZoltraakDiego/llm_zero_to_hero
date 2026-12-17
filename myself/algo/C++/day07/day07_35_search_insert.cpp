#include <iostream>
#include <vector>
using namespace std;

// ===== 35. 搜索插入位置 =====
// 升序数组，返回 target 应插入的下标（存在则返回它的下标）。
// 本质就是 lowerBound：第一个 >= target 的位置。
// 目标：O(log n)。返回 l 即可，l == n 表示插到末尾，不需要特判。
int searchInsert(vector<int>& nums, int target) {
    // TODO：左闭右开 [l, r)，找第一个 >= target
    int n = nums.size();
    int left = 0;
    int right = n;

    while(left < right){
        int mid = left + (right - left) / 2;
        if(nums[mid] < target){
            left = mid + 1;
        }
        else{
            right = mid;
        }
        }
    return left;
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

void check(vector<int> nums, int target, int expect) {
    vector<int> input = nums;
    int got = searchInsert(input, target);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "nums = " << fmt(nums) << ", target = " << target
         << "  expect: " << expect << "  actual: " << got << endl;
}

int main() {
    check({1, 3, 5, 6}, 5, 2);   // 存在
    check({1, 3, 5, 6}, 2, 1);   // 插中间
    check({1, 3, 5, 6}, 7, 4);   // 插末尾
    check({1, 3, 5, 6}, 0, 0);   // 插开头
    check({1}, 0, 0);            // 单元素，插前面
    check({1}, 2, 1);            // 单元素，插后面
    check({1, 3}, 2, 1);         // 两元素中间
    return 0;
}
