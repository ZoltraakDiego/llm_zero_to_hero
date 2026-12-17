#include <iostream>
#include <vector>
using namespace std;

// ===== 34. 在排序数组中查找元素的第一个和最后一个位置 =====
// 升序数组（可能有重复），返回 target 的 [first, last]；不存在返回 [-1, -1]。
// 做法：两次二分。
//   first = lowerBound(target)         第一个 >= target
//   last  = upperBound(target) - 1     第一个 > target 再减 1
// 高危坑：lowerBound 可能返回 n，取到之后要检查 a[first] == target 才算存在。
// 目标：O(log n)。不要「找到一个再往两边线性扫」——全数组都是 target 时退化成 O(n)。
//
// 【缝模型：lowerBound / upperBound 返回的是「缝」，不是「下标」】
//   n 个元素之间有 n + 1 个缝（0..n 都能插），缝 k 左边是 a[0..k-1]：
//
//     下标:   0   1   2   3   4   5
//     元素:   5   7   7   8   8   10          target = 8
//     缝:   ^0  ^1  ^2  ^3  ^4  ^5  ^6
//
//     lowerBound(8) = 3  → 第一个 >= 8 = 第一个 8 的下标（左端，直接可用）
//     upperBound(8) = 5  → 第一个 >  8 = 10 的下标（右端，8 的右边一格）
//
//   所有 == 8 的元素正好夹在 [lowerBound, upperBound) 里，即下标 3、4。
//   所以：最后一个 == target 的下标 = upperBound - 1。
//   不是「修正」，而是 upperBound 本来就多走了一格：target 重复 k 次时
//     lowerBound = L, upperBound = L + k, 最后下标 = L + k - 1 = upperBound - 1。
//
//   等价写法（C++ 迭代器）—— 同一个东西，都是「尾后」语义：
//     auto it = upper_bound(v.begin(), v.end(), t);   // it 指向 end()
//     int last = *(it - 1);                            // 所以必须 -1
//   lower_bound ≈ begin，upper_bound ≈ end，答案区间 = [begin, end)。
//
// 【为什么必须先判存在，才能用 upperBound - 1】
//   - target 存在 k 个： L=3, R=5 → R-1=4   OK  最后一个 target
//   - target 不存在：    L=3, R=3 → R-1=2   错  那是个比 target 小的数
//   - target 比所有数大：L=n, R=n → R-1=n-1 错  那是最后一个元素
//   后两种 L == R（两个缝重合，中间没夹任何东西），R-1 全是废话。
//   所以顺序固定：先确认 (没跑到 n) 且 (a[L] == target)，再算 R-1。
//
// 【越界这条命的教训】
//   lowerBound 返回值的合法范围是 [0, n]（n+1 个缝），只有 < n 时才是合法下标。
//   vector::operator[] 不检查越界，nums[n] 是 UB：可能崩、可能静默读到垃圾。
vector<int> searchRange(vector<int>& nums, int target) {
    // 旧写法 if(nums.empty()){...} 已删：它只能挡 n == 0，挡不住「target 比所有数都大」（lr == n）。
    // 现在由下面那行 || 统一兜住两种情形，n == 0 时 lr = 0 >= 0 也直接返回。
    // lambda 版 helper：[] 捕获列表为空（不引用外部变量）；a 是参数，不需要捕获。
    // 两个 lambda 都用左闭右开 [l, r)，跟 day07_binary_search_template.cpp 同构。
    auto lowerBound = [](vector<int>& a,int t){
        int l = 0,r = (int)a.size();
        while(l < r){ // [l,r)
            int mid = l + (r - l) / 2;
            if(a[mid] < t){    // mid 一定不是答案（它 < t），排除，走右半
                l = mid + 1;
            }
            else{
                r = mid;
            }
        }
        return l;
    };
    int lr = lowerBound(nums,target);   // 缝：第一个 >= target 的位置，范围 [0, n]
    // 两个条件缺一不可，且顺序不能反（|| 短路：先判范围，再解引用）：
    //   1) lr >= n：说明所有数都 < target，缝跑到末尾之外（含 n == 0 的空数组）
    //   2) nums[lr] != target：没跑到外面，但可能落在「第一个 > target」上（如 {1,3}, t=2 → lr=1, nums[1]=3）
    if(lr >= (int)nums.size() || nums[lr] != target){
        return {-1,-1};
    }
    // upperBound：和 lowerBound 只差一个等号，返回第一个 > target 的缝
    auto higherBound = [](vector<int> &a, int t)
    {
        int l = 0, r = (int)a.size();
        while (l < r)
        { // [l,r)
            int mid = l + (r - l) / 2;
            if (a[mid] <= t)
            {   // 等号的作用：等于 t 的也划进左边排掉，剩下的第一个就是「第一个 > t」
                l = mid + 1;
            }
            else
            {
                r = mid;
            }
        }
        return l;
    };
    // rr 是缝：第一个 > target 的位置（8 的例子是 5，指向 10）
    // rr - 1 才是最后一个 == target 的下标（5 - 1 = 4）
    int rr = higherBound(nums,target);

    return {lr,rr-1};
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
    vector<int> input = nums;
    vector<int> got = searchRange(input, target);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "nums = " << fmt(nums) << ", target = " << target
         << "  expect: " << fmt(expect) << "  actual: " << fmt(got) << endl;
}

int main() {
    check({5, 7, 7, 8, 8, 10}, 8, {3, 4});
    check({5, 7, 7, 8, 8, 10}, 6, {-1, -1});
    check({}, 0, {-1, -1});
    check({1}, 1, {0, 0});
    check({1}, 0, {-1, -1});
    check({2, 2}, 2, {0, 1});          // 全相等
    check({1, 2, 2, 2, 3}, 2, {1, 3}); // 中间一段重复
    check({1, 2, 3}, 1, {0, 0});       // 开头单个
    check({1, 2, 3}, 3, {2, 2});       // 结尾单个
    return 0;
}
