#include <iostream>
#include <vector>
using namespace std;

// ===== Day 07：二分模板 =====
//
// 【核心：为什么是 mid - 1，为什么是 <=】
//   二分只有一条铁律：比较完 a[mid] 之后，mid 必须从「候选集」里消失。
//   写 mid - 1 还是 mid，不取决于规则，取决于 r 代表什么：
//
//     [l, r]：r = 最后一个候选下标      → 排除 mid 要写 r = mid - 1（mid 本来是候选）
//     [l, r)：r = 第一个「不候选」的位置 → 排除 mid 只写 r = mid（mid 本来就不在候选里）
//
//   两件事完全一样，只是 r 的记账口径差 1，所以开区间少减一次。
//   左边不对称：l 永远是「包含的」，所以任何写法都是 l = mid + 1。
//
//   while 条件也不是规则，它唯一的作用是问「候选集还非空吗」，用长度推：
//     [l, r] 长度 = r - l + 1，非空 <=> l <= r（l == r 还剩 1 个候选，必须检查）
//     [l, r) 长度 = r - l，    非空 <=> l < r  （l == r 已是空集）
//
//   四组搭配只有两组对：
//     r = n - 1 + while (l <= r)  OK
//     r = n     + while (l < r)   OK
//     r = n - 1 + while (l < r)   错：漏掉最后一个候选（a=[1], t=1 直接返回 -1）
//     r = n     + while (l <= r)  错：l == r == n 时读 a[n]，越界
//   同一个 `l < r` 在两种写法里意思不同：闭区间是「至少 2 个候选」，开区间是「至少 1 个」。
//
// 【一个写死循环的判据】
//   每个分支结束后问两点：候选集长度是否严格变小？变小的部分里是否只有 mid？
//   多踢了（如 r = mid - 2）会漏答案，没踢（如 l = mid）会死循环。
//
// 【高危坑】
//   1) l = mid 原地死循环：mid 取下整时 mid == l，长度不变。
//      唯一合法场景是「找最后一个满足条件的位置」（mid 可能是答案，不能排），
//      那时必须配 mid = l + (r - l + 1) / 2 取上整，且 r 是闭区间。今天五题都用不到。
//   2) mid 一律写 l + (r - l) / 2，不要 (l + r) / 2（大数组溢出）。
//   3) while (l <= r) 配 r = mid - 1；while (l < r) 配 r = mid，别串。

// 左闭右闭 [l, r]：找到返回下标，找不到返回 -1
int binarySearch(vector<int>& a, int target) {
    // 区间语义：l..r 全是「答案还可能的下去标」。l == r 时还剩 1 个候选，
    // 所以必须 while (l <= r)，写成 l < r 会漏掉最后一个候选。
    int n = a.size();      // 建议改 (int)a.size()：size_t -> int 是隐式窄化
    int l = 0;
    int r = n-1;           // 闭区间：r 指向最后一个候选下标
    while(l <= r){
        int mid = l + (r-l) / 2;
        if(a[mid] < target){
            l = mid + 1;   // 排除 mid；l 是「包含的」，所以 +1
        }
        else if(a[mid] == target){
            return mid;    // 命中就返回，答案唯一
        }
        else{
            r = mid - 1;   // 排除 mid；r 是「包含的」，所以要 -1
        }
    
    }
    // 退出时 l == r + 1，候选集已空，说明不存在
    return -1;
}

// 左闭右开 [l, r)：第一个 >= target 的位置；找不到返回 n
int lowerBound(vector<int>& a, int target) {
    // 区间语义：候选是 [l, r)。r 不是候选下标，而是「第一个不候选的位置」，
    // 所以初值是 n（不是 n - 1），排除 mid 时写 r = mid 而不是 r = mid - 1。
    int n = a.size();
    int l = 0;
    int r = n;          // 开区间；全不满足时 l 走到 n，正好就是「找不到」
    // 候选非空 <=> r - l > 0 <=> l < r
    while(l<r){
        int mid = l + (r-l)/2;
        if(a[mid] < target){
            l = mid + 1;    // mid 不可能是答案，排除
        }
        else{
            r = mid;        // mid 可能是答案，保留 -> 区间变成 [l, mid)，mid 顺手被排除
        }
    }
    // 结束时 l == r：左边全 < target，右边全 >= target，l 就是第一个 >= target 的位置
    return l;
}

// 左闭右开 [l, r)：第一个 > target 的位置；找不到返回 n
int upperBound(vector<int>& a, int target) {
    // 和 lowerBound 只差一个等号：把「等于 target 的那一段」也划进左边排掉，
    // 剩下的第一个位置就是第一个 > target 的位置。所以 34 题里 upperBound - 1 就是最后一个 target。    
    int n = a.size();
    int l = 0;
    int r = n;
    // TODO 2：while (l < r)
    while (l < r)
    {
        int mid = l + (r - l) / 2;
        if (a[mid] <= target)
        {   // 注意这里是 <=
            l = mid + 1;
        }
        else
        {
            r = mid;
        }
    }
    return l;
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

void checkBinary(vector<int> a, int target, int expect) {
    int got = binarySearch(a, target);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "binarySearch(" << fmt(a) << ", " << target << ")"
         << "  expect: " << expect << "  actual: " << got << endl;
}

void checkLower(vector<int> a, int target, int expect) {
    int got = lowerBound(a, target);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "lowerBound(" << fmt(a) << ", " << target << ")"
         << "  expect: " << expect << "  actual: " << got << endl;
}

void checkUpper(vector<int> a, int target, int expect) {
    int got = upperBound(a, target);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "upperBound(" << fmt(a) << ", " << target << ")"
         << "  expect: " << expect << "  actual: " << got << endl;
}

int main() {
    vector<int> a = {1, 3, 5, 6};

    checkBinary(a, 5, 2);
    checkBinary(a, 0, -1);
    checkBinary(a, 7, -1);
    checkBinary({1}, 1, 0);
    checkBinary({}, 1, -1);

    checkLower(a, 0, 0);
    checkLower(a, 1, 0);
    checkLower(a, 2, 1);
    checkLower(a, 5, 2);
    checkLower(a, 6, 3);
    checkLower(a, 7, 4);                       // 越界 -> n
    checkLower({1, 2, 2, 2, 3}, 2, 1);         // 重复元素
    checkLower({1, 2, 2, 2, 3}, 4, 5);
    checkLower({}, 1, 0);                      // 空数组

    checkUpper(a, 0, 0);
    checkUpper(a, 1, 1);
    checkUpper(a, 2, 1);
    checkUpper(a, 5, 3);
    checkUpper(a, 6, 4);
    checkUpper(a, 7, 4);
    checkUpper({1, 2, 2, 2, 3}, 2, 4);         // 重复元素
    checkUpper({}, 1, 0);

    return 0;
}
