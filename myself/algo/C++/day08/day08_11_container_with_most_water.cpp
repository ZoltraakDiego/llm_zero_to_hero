#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ===== 11. 盛最多水的容器 =====
// 面积 = (r - l) * min(height[l], height[r])。
// 目标：O(n) 时间 / O(1) 空间（不能写 O(n^2) 暴力）。
// 核心：固定一边往里挪，宽度只会变小；想让面积更大只能让 min 变大。
// -> 必须移动较矮的那一边。移动较高的一边，min 不会升、宽度还变小，面积必减。
int maxArea(vector<int>& height) {
    // TODO：l = 0, r = n - 1
    // while (l < r)：
    //   ans = max(ans, (r - l) * min(height[l], height[r]))
    //   移动较矮的一边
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

void check(vector<int> height, int expect) {
    vector<int> input = height;
    int got = maxArea(input);
    cout << (got == expect ? "[PASS] " : "[FAIL] ")
         << "height = " << fmt(height)
         << "  expect: " << expect << "  actual: " << got << endl;
}

int main() {
    check({1, 8, 6, 2, 5, 4, 8, 3, 7}, 49);
    check({1, 1}, 1);
    check({4, 3, 2, 1, 4}, 16);
    check({1, 2, 1}, 2);
    check({1, 2, 4, 3}, 4);
    check({2, 3, 4, 5, 18, 17, 6}, 17);
    return 0;
}
