#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

// ===== 215. 数组中的第 K 个最大元素 =====
// 返回升序排序后第 k 大的元素（k 从 1 开始，等价于升序下标 n - k）。
//
// ------------------------------------------------------------------
// 一、三种解法与复杂度
// ------------------------------------------------------------------
//   解法              时间               空间   适用场景
//   全排序 + 索引     O(n log n)         O(1)*  一次查询、数据量小
//   小根堆（主解）     O(n log k)         O(k)   k << n、流式/内存受限
//   nth_element       O(n) 平均          O(1)*  只要第 k 个，不需要顺序
//   quickselect       O(n) 平均 / O(n²)最坏 O(1)  面试进阶（今天不做）
//   * 原地改数组
//
// n = 2e6 实测（-O2，同一批随机数据，三种解法结果完全一致）：
//   k = 1       整堆 heapify 165ms   边压边弹 6ms     sort 105ms
//   k = 10      整堆 heapify 177ms   边压边弹 15ms    sort 104ms
//   k = 1000    整堆 heapify 152ms   边压边弹 44ms    sort 101ms
//   k = 1000000 整堆 heapify 91ms    边压边弹 115ms   sort 104ms
//   结论：k 小时「堆里只留 k 个」碾压排序（k=10 差一个数量级）；
//         k 接近 n 时整堆构造反而更快。复杂度要和 k、n 的关系一起看。
//
// ------------------------------------------------------------------
// 二、为什么「取最大的 k 个」反而要用【小根堆】（反直觉，视频里讲的就是这个）
// ------------------------------------------------------------------
//   关键不是「数大就用大根堆」，而是看【堆顶要代表什么】。
//
//   堆顶 = 候选集的极值，而且它一定是最先被踢出去的那一个。
//   所以堆顶的身份 = 「我随时准备淘汰谁」 = 候选集的【门槛】。
//
//   我们要让堆里只留「最大的 k 个」。那这 k 个里谁最没用？-> 最小的那个。
//   它离第 k 名最远，第一个该被踢。所以门槛必须是「这 k 个里最小的」
//   -> 堆顶要能快速拿到最小值 -> 小根堆（top = min）。
//
//   于是整个过程只有一句话：堆顶 = 当前的「第 k 大候选」。
//     · 新数 >  堆顶：它比现役第 k 名强，挤进来，原堆顶滚蛋；
//     · 新数 <= 堆顶：它最多排第 k+1，放着也是占坑，弹掉，堆顶不动。
//   循环结束后堆顶正好是答案，不需要任何额外操作。
//
//   反过来，为什么大根堆不行？
//     · 大根堆 top = 全局最大，只能回答「第 1 大」；
//     · 想拿第 k 大，要么弹 k-1 次（O(k log n)，k 大就退化），
//       要么先把整个数组建成堆（O(n) 空间，丢掉「只留 k 个」的意义）。
//
//   口诀：**留最大的 k 个 -> 用小根堆；留最小的 k 个 -> 用大根堆。
//         堆顶是「k 个候选里的淘汰者」，不是「全体里的第一名」。**
//
//   （更一般的说法：堆适合「只要一侧的极值」的场景，因为堆顶就是门槛，
//     比门槛差的直接丢掉；210/347/703/295 都是这个思路的变形。）
//
// ------------------------------------------------------------------
// 三、priority_queue 语法备忘
// ------------------------------------------------------------------
//   #include <queue>                                            // 不是 <vector>
//   priority_queue<int> maxHeap;                                // 大根堆（默认 less）
//   priority_queue<int, vector<int>, greater<int>> minHeap;     // 小根堆（greater！）
//   反直觉点：第三个参数语义是「谁的优先级更低」，greater 让小的先出 -> 小根堆。
//   操作：push(x) / top() / pop() / size() / empty()
//   注意：pop() 不返回被弹的元素；不能遍历（没有 begin/end/front）。
//
// ------------------------------------------------------------------
// 四、踩坑记录（2026-12-14）
// ------------------------------------------------------------------
//   坑：一开始写成 pq(nums.begin(), nums.end())，用「迭代器区间构造」直接整数组
//       heapify，再 pop 到 size == k。这写法本身没错（建堆是 O(n)），
//       但复杂度变成 O(n + (n-k) log n)：代价跟着 n-k 走，k 越小越亏
//       （k=1 时 165ms > 排序 105ms，因为弹了 n-1 次、每次 log n）。
//       根因：把「根本不需要的 n-k 个元素」也放进了堆里，
//             丢掉了「堆里只留 k 个」这个核心思想。
//   正解：边压边弹，堆大小恒 <= k -> O(n log k)，代价与 k 挂钩而不是 n-k。
//
//   参考视频：
//     · 堆 / 堆排序 / 优先队列基础：https://www.bilibili.com/video/BV1AF411G7cA?t=650.2
//     · 为什么取最大的前 k 个反而用小根堆（本文第二节的来源）：
//       https://www.bilibili.com/video/BV1Xg41167Lz/?spm_id_from=333.337.search-card.all.click
//
// ------------------------------------------------------------------
// 五、保留的另两个解法（作对照，不参与编译）
// ------------------------------------------------------------------
// 排序版：O(n log n)，两行，作基线
// int findKthLargest(vector<int>& nums, int k) {
//     sort(nums.begin(), nums.end());
//     return nums[(int)nums.size() - k];
// }
//
// 整堆 heapify 版：O(n + (n-k) log n)，k 接近 n 时比边压边弹快
// int findKthLargest(vector<int>& nums, int k) {
//     priority_queue<int, vector<int>, greater<int>> minHeap(nums.begin(), nums.end());
//     while ((int)minHeap.size() > k) minHeap.pop();
//     return minHeap.top();
// }
//
// ===== 主解法：边压边弹，O(n log k) / O(k) =====
int findKthLargest(vector<int> &nums, int k)
{
    // 小根堆：堆顶 = 当前 k 个候选里最小的那个 = 「第 k 名」的门槛
    priority_queue<int, vector<int>, greater<int>> minHeap;
    for(int i:nums){
        minHeap.push(i);
        // 堆里永远只留最大的 k 个：多出来的那个是这 k+1 个里最小的，活该被淘汰
        if((int)minHeap.size() > k){
            minHeap.pop();          // 弹堆顶 = 弹掉当前最小的
        }
    }
    // 堆顶 = 「这 k 个里最小的」 = 全体里第 k 大，直接返回
    return minHeap.top();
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
    int got = findKthLargest(input, k);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "nums = " << fmt(nums) << ", k = " << k
         << "  expect: " << expect << "  actual: " << got << endl;
}

int main() {
    check({3, 2, 1, 5, 6, 4}, 2, 5);          // 示例 1
    check({3, 2, 3, 1, 2, 4, 5, 5, 6}, 4, 4); // 示例 2（有重复）
    check({1}, 1, 1);                          // 单元素
    check({2, 1}, 1, 2);                       // k = 1
    check({2, 1}, 2, 1);                       // k = n
    check({7, 7, 7}, 2, 7);                    // 全相等
    check({-1, -2}, 2, -2);                    // 负数
    check({5, 2, 4, 1, 3, 6}, 3, 4);           // 1..6 的第 3 大 = 4
    return 0;
}
