#include <iostream>
#include <vector>
using namespace std;

// ===== 33. 搜索旋转排序数组 =====
// 升序数组在某个下标旋转，值互不相同。要求 O(log n) 找 target。
//
// 【先建立一个不会错的心像：旋转数组里没有「降序段」】
//
//     原数组:   0 1 2 4 5 6 7
//     旋转后:   4 5 6 7 0 1 2
//                      ↑
//                   唯一一次下降（7 -> 0，在「最大值 -> 最小值」的接缝上）
//
//   整条数组只有 1 个下降点，所以任何一段子区间都是：
//      升序 + 末尾最多掉一次，掉完还是升序。
//   永远不会出现「整段降序」。
//
//   推论（这是本题「两端都要卡」的依据）：
//     有序的那半一定是升序 -> 最小值在左端、最大值在右端
//     -> 「target 在段内」= 同时卡住左右两个值域端点。
//   只写一个不等式 = 把段外的一切都放进来。
//
// 【核心：mid 落下时，两半里必有一半是「整体升序」】
//   mid 把 [l, r) 切成左半 [l, mid] 和右半 [mid, r)，两半覆盖了整个区间，
//   而区间里最多只有 1 个下降点 -> 它只能落在其中一半 -> 另一半必升序。
//   不需要假设，靠「数下降点」就能证。
//
// 【算法形状：不问「nums[mid] 比 target 大还是小」，而问两个问题】
//   第 1 问：哪半是升序？（检测左半：nums[l] <= nums[mid]）
//   第 2 问：target 在不在那半的值域里？
//            在  -> 收缩到这一半（可以放心区间判断，因为它是升序、值域连续）
//            不在 -> 收缩到另一半（反向推）
//
// 【本实现用的约定：左闭右开 [l, r)，r 是「第一个不候选的位置」】
//   l = 0, r = n, while (l < r)，右端候选是 nums[r-1]（不是 nums[r]！）
//   两种约定都能写对，但一题之内不能换；本文件全部按开区间。
//
// 【本题踩过的 3 个坑，全是端点】
//   1) 右半检查里写了 nums[r] -> r 可能等于 n，越界读（UB，会崩或静默错）
//   2) 右半包含判断只卡了上界（nums[mid] >= target && nums[r-1] >= target）
//      -> [10,4,5,9], target=4 被判成「在有序右半 [5,9] 里」，随机对拍 3.3% 错
//   3) 以为右半是降序 -> 心里默认「左大右小」-> 上面的单边检查就显得「合理」
//
// 【高危坑】
//   1) 左半有序判据：闭区间写法下必须 nums[l] <= nums[mid]（l == mid 时 < 会漏）；
//      本写法（开区间）下 l == mid 时右半为空，写 < 只是不严谨、不会错，但建议统一写 <=。
//   2) 有序半段的包含判断必须卡两端，且端点要和约定对齐。
//   3) 本题值互不相同；有重复元素（81 题）还要处理 nums[l] == nums[mid] == nums[r] 的退化。
// 你那版「先找旋转点再二分」是两次二分，也合法；今天要求一次二分的这版。
int search(vector<int>& nums, int target) {
    // 约定：左闭右开 [l, r)。r 不是候选，候选是 nums[l .. r-1]。
    int n = nums.size();     // 建议 (int)nums.size()
    int l = 0,r = n;
    while(l < r)             // 候选非空 <=> r - l > 0
    {
        int mid = l + (r - l) / 2;
        if(nums[mid] == target){
            return mid;
        }
        else if (nums[l] < nums[mid]) // 左半 [l, mid] 整体升序
        {
            // 升序段的值域 = [nums[l], nums[mid]]，左右两端都要卡。
            // mid 本身已在上面判过 != target，这里含不含它都无害。
            if(target >= nums[l] && target <= nums[mid]){
                r = mid;          // mid 不可能是答案，[l, mid] 变 [l, mid)
            }
            else{
                l = mid + 1;      // mid 也排除了，去右边
            }
        }
        else{ // 左半有下降点 -> 右半 [mid, r) 必升序
            // 注意右端是 r - 1（最后一个候选），不是 r；
            // 而且必须是「target >= 左端 && target <= 右端」，两个不等式缺一不可。
            if(target >= nums[mid] && target <= nums[r-1]){
                l = mid + 1;      // 在右半值域内，但 mid 已排除 -> mid + 1
            }
            else{
                r = mid;          // 不在右半 -> 只可能在左半边
            }
        }
        
    }

    // 循环退出时 l == r，候选区间为空 -> 不存在
    // （这里原先留着一组按闭区间写的 TODO 草稿，已删除：它与本文件的左闭右开实现矛盾，留着会误导下次复习）
    return -1;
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
    int got = search(input, target);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "nums = " << fmt(nums) << ", target = " << target
         << "  expect: " << expect << "  actual: " << got << endl;
}

int main() {
    check({4, 5, 6, 7, 0, 1, 2}, 0, 4);   // 示例 1
    check({4, 5, 6, 7, 0, 1, 2}, 3, -1);  // 示例 2
    check({1}, 0, -1);                    // 示例 3
    check({1}, 1, 0);                     // 单元素命中
    check({1, 3}, 3, 1);                  // 两元素，目标在右半
    check({3, 1}, 1, 1);                  // 两元素，目标在旋转点后
    check({3, 1}, 3, 0);                  // 两元素，目标在旋转点前
    check({5, 1, 3}, 5, 0);               // 目标就是 l 本身
    check({4, 5, 6, 7, 0, 1, 2}, 2, 6);   // 目标在最右端
    check({4, 5, 6, 7, 0, 1, 2}, 4, 0);   // 目标在最左端
    return 0;
}
