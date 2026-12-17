#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <utility>
using namespace std;

// ===== 347. 前 K 个高频元素 =====
// 返回出现频率最高的 k 个元素，顺序不限（题目保证答案唯一）。
// 思路：先数频次（哈希），再在「频次」上做 215 —— 小根堆存 {频次, 数字}。
// 复杂度：堆解法 O(n log k)；桶排序 O(n)。
// 高危坑：pair 是 (频次, 数字)，不是 (数字, 频次)——默认比较先比 first。
vector<int> topKFrequent(vector<int>& nums, int k) {
    // TODO 1：unordered_map<int,int> cnt; 计数
    unordered_map<int,int> cnt;
    priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> minHeap;
    vector<int> ans;

    for(int i:nums){
        cnt[i]++;
    }

    // TODO 2：priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
    //         push({cnt, num})，size() > k 就 pop
    for(auto& [num,con] : cnt){
        minHeap.push({con,num});
        if((int)minHeap.size() > k){
            minHeap.pop();
        }
    }
    // TODO 3：把堆里的 second 收集起来返回
    while(!minHeap.empty()){
        pair<int,int> p = minHeap.top();
        ans.push_back(p.second);
        minHeap.pop();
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
    vector<int> got = topKFrequent(input, k);
    sort(got.begin(), got.end());          // 顺序不限，排序后比较
    sort(expect.begin(), expect.end());
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "nums = " << fmt(nums) << ", k = " << k
         << "  expect: " << fmt(expect) << "  actual: " << fmt(got) << endl;
}

int main() {
    check({1, 1, 1, 2, 2, 3}, 2, {1, 2});              // 示例 1
    check({1}, 1, {1});                                 // 单元素
    check({1, 2}, 2, {1, 2});                           // k = 种类数
    check({4, 1, -1, 2, -1, 2, 3}, 2, {-1, 2});         // 负数
    check({1, 1, 1, 2, 2, 3}, 1, {1});                  // k = 1，答案唯一
    check({1, 2, 3, 1, 2, 1}, 2, {1, 2});               // 频次 3 / 2 / 1
    return 0;
}
