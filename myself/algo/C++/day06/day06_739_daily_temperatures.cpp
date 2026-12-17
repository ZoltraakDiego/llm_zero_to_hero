#include <iostream>
#include <vector>
#include <stack>
using namespace std;

// ===== 739. 每日温度 =====
// ans[i] = 从第 i 天起，还要等几天才会更暖；等不到就是 0。
// 目标：O(n)。核心：栈里存下标，栈内温度从底到顶递减。
vector<int> dailyTemperatures(vector<int>& T) {
    int n = T.size();
    vector<int> ans(n, 0);
    stack<int> st;  // 存下标

    for (int i = 0; i < n; i++) {
        // TODO 1：while 栈非空 且 栈顶那天的温度 < 今天
        //   弹出下标 j，ans[j] = i - j
        int j=-1;
        while(!st.empty() && T[st.top()]<T[i]){
            j = st.top();
            st.pop();
            ans[j] = i - j;
        }
        // TODO 2：把 i 压栈
        st.push(i);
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

void check(vector<int> T, vector<int> expect) {
    vector<int> input = T;
    vector<int> got = dailyTemperatures(input);
    bool ok = (got == expect);

    cout << (ok ? "[PASS] " : "[FAIL] ")
         << "T = " << fmt(T)
         << "  expect: " << fmt(expect)
         << "  actual: " << fmt(got) << endl;
}

int main() {
    check({73, 74, 75, 71, 69, 72, 76, 73}, {1, 1, 4, 2, 1, 1, 0, 0});  // 示例 1
    check({30, 40, 50, 60}, {1, 1, 1, 0});                              // 示例 2
    check({30, 60, 90}, {1, 1, 0});                                     // 示例 3
    check({90, 80, 70}, {0, 0, 0});                                     // 递减：全等不到
    check({70, 70, 70}, {0, 0, 0});                                     // 相等不算更暖
    check({55}, {0});                                                   // 单元素
    check({34, 80, 80, 34, 34, 80, 80, 80}, {1, 0, 0, 2, 1, 0, 0, 0});  // 重复温度
    return 0;
}
