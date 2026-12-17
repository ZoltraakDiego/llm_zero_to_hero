#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;

// ===== 49. 字母异位词分组 =====
// LeetCode 提交：2026-12-01 19:28，130/130，25 ms
vector<vector<string>> groupAnagrams(vector<string>& strs) {
    unordered_map<string, vector<string>> hashmap;
    for (string str : strs) {
        string str_cp = str;
        sort(str_cp.begin(), str_cp.end());

        auto it = hashmap.find(str_cp);
        if (it != hashmap.end()) {
            it->second.push_back(str);
        } else {
            vector<string> ss;
            ss.push_back(str);
            hashmap[str_cp] = ss;
        }
    }

    vector<vector<string>> ans;
    for (auto& [k, v] : hashmap) {
        ans.push_back(v);
    }
    return ans;
}

// ================= 测试代码 =================

string fmtStrs(const vector<string>& v) {
    string s = "[";
    for (int i = 0; i < (int)v.size(); i++) {
        if (i) s += ",";
        s += "\"" + v[i] + "\"";
    }
    return s + "]";
}

string fmt(const vector<vector<string>>& g) {
    string s = "[";
    for (int i = 0; i < (int)g.size(); i++) {
        if (i) s += ", ";
        s += "[";
        for (int j = 0; j < (int)g[i].size(); j++) {
            if (j) s += ",";
            s += "\"" + g[i][j] + "\"";
        }
        s += "]";
    }
    return s + "]";
}

vector<vector<string>> normalize(vector<vector<string>> g) {
    for (auto& v : g) sort(v.begin(), v.end());
    sort(g.begin(), g.end());
    return g;
}

void check(vector<string> strs, vector<vector<string>> expect) {
    vector<string> input = strs;
    vector<vector<string>> got = groupAnagrams(input);
    bool ok = (normalize(got) == normalize(expect));

    cout << (ok ? "[PASS] " : "[FAIL] ")
         << "strs = " << fmtStrs(strs)
         << "  expect: " << fmt(expect)
         << "  actual: " << fmt(got) << endl;
}

int main() {
    check({"eat", "tea", "tan", "ate", "nat", "bat"},
          {{"bat"}, {"nat", "tan"}, {"ate", "eat", "tea"}});
    check({""}, {{""}});
    check({"a"}, {{"a"}});
    check({"ab", "ba", "abc", "cba", "bac"},
          {{"ab", "ba"}, {"abc", "bac", "cba"}});
    check({"", ""}, {{"", ""}});          // 两个空串同组
    check({"abc", "def"}, {{"abc"}, {"def"}});
    return 0;
}
