#include <iostream>
#include <vector>
#include <deque>
using namespace std;

// ===== 239. 滑动窗口最大值 =====
// 返回每个长度为 k 的窗口的最大值。目标 O(n)。
// 核心：deque 存下标，nums[dq] 从队头到队尾递减。
vector<int> maxSlidingWindow(vector<int>& nums, int k) {
    deque<int> dq;      // 存下标
    vector<int> ans;

    for (int i = 0; i < (int)nums.size(); i++) {
        // TODO 1：队头过期（下标 <= i-k）就 pop_front
        while (!dq.empty() && dq.front() <= i - k )
        {
            dq.pop_front();
        }
        // TODO 2：队尾比当前元素小（或等）就 pop_back
        while(!dq.empty() && nums[dq.back()] <= nums[i]){
            dq.pop_back();
        }
        dq.push_back(i);
        // TODO 3：push_back(i)
        
        // TODO 4：窗口成形（i >= k-1）时，队头下标对应的值就是最大值
        if(i >= k-1){
            ans.push_back(nums[dq.front()]);
        }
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

void check(vector<int> nums, int k, vector<int> expect) {
    vector<int> input = nums;
    vector<int> got = maxSlidingWindow(input, k);
    bool ok = (got == expect);

    cout << (ok ? "[PASS] " : "[FAIL] ")
         << "nums = " << fmt(nums) << ", k = " << k
         << "  expect: " << fmt(expect)
         << "  actual: " << fmt(got) << endl;
}

int main() {
    check({1, 3, -1, -3, 5, 3, 6, 7}, 3, {3, 3, 5, 5, 6, 7});  // 示例 1
    check({1}, 1, {1});                                          // 单元素
    check({1, -1}, 1, {1, -1});                                  // k=1
    check({9, 11}, 2, {11});                                     // 窗口覆盖全数组
    check({4, -2}, 2, {4});                                      // 两元素
    check({1, 3, 1, 2, 0, 5}, 3, {3, 3, 2, 5});                  // 多窗口
    check({7, 2, 4}, 2, {7, 4});                                 // 递减后回升
    check({1, 2, 3, 4}, 4, {4});                                 // k = n
    check({5, 5, 5}, 2, {5, 5});                                 // 全相等
    return 0;
}
