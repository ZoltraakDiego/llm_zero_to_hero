#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>
using namespace std;

// ===== 84. 柱状图中最大的矩形 =====
// 对每根柱子，求以它的高度为高的最大矩形：向左右延伸到第一个更矮的柱子。
// 目标：O(n)。提示：单调递增栈（存下标）；末尾补 0 结算剩余柱子。
int largestRectangleArea(vector<int>& heights) {
    heights.push_back(0);   // 哨兵：保证最后所有柱子都被结算
    stack<int> st;          // 存下标，heights[st] 从底到顶递增
    int best = 0;

    for (int i = 0; i < (int)heights.size(); i++) {
        // TODO 1：while 栈非空 且 heights[st.top()] > heights[i]
        while(!st.empty() && heights[st.top()] > heights[i]){
            int j = st.top();
            st.pop();
            int h = heights[j];

            int left = -1;
            if(!st.empty()){
                left = st.top();
            }

            int w = i - left - 1;
            best = max(best,h*w);
        }
        st.push(i);
        //   弹出 j；高 = heights[j]；
        //   左边界 = 弹完后的新栈顶（栈空则为 -1）；
        //   宽 = i - 左边界 - 1；更新 best。
        // TODO 2：把 i 压栈
    }

    return best;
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

void check(vector<int> h, int expect) {
    vector<int> input = h;
    int got = largestRectangleArea(input);
    bool ok = (got == expect);

    cout << (ok ? "[PASS] " : "[FAIL] ")
         << "heights = " << fmt(h)
         << "  expect: " << expect
         << "  actual: " << got << endl;
}

int main() {
    check({2, 1, 5, 6, 2, 3}, 10);      // 示例 1
    check({2, 4}, 4);                    // 示例 2
    check({1, 1}, 2);                    // 两根等高
    check({6, 2, 5, 4, 5}, 12);          // 中间高两边低
    check({1}, 1);                       // 单根
    check({0}, 0);                       // 高度 0
    check({2, 1, 2}, 3);                 // 谷底向两边延伸
    check({4, 2, 0, 3, 2, 5}, 6);        // 含 0 隔断
    check({1, 2, 2}, 4);                 // 并列高柱
    return 0;
}
