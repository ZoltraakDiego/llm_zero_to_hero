#include <iostream>
#include <string>
#include <stack>
#include <cctype>
using namespace std;

// ===== 394. 字符串解码 =====
// 规则：k[encoded_string] 表示 encoded_string 重复 k 次；可以嵌套。
// 目标：O(解码后长度) 量级。
// 思路：两个栈——一个存重复次数，一个存进入括号前的外层字符串。
string decodeString(string s) {
    stack<int> nums;
    stack<string> strs;
    int num = 0;
    string cur;

    for (char c : s) {
        if (isdigit(c)) {
            // TODO 1：累积数字（可能是多位数，如 12[a]）
            num = num*10 + (c-'0');
        } else if (c == '[') {
            // TODO 2：把 num 和 cur 压栈；然后 num 清零、cur 清空
            nums.push(num);
            num = 0;
            strs.push(cur);
            cur.clear();
        } else if (c == ']') {
            // TODO 3：弹出 k 和外层字符串 prev
            //   把 cur 重复 k 次，拼到 prev 后面，作为新的 cur
            string prev = strs.top();
            strs.pop();
            int k = nums.top();
            nums.pop();
            string part = cur;

            for(int i=0;i<(k-1);i++){
                cur+=part;
            }
            cur = prev + cur;
        } else {
            // TODO 4：普通字符拼到 cur
            cur += c;
        }
    }
    return cur;
}

// ================= 测试代码 =================

void check(string s, string expect) {
    string got = decodeString(s);
    bool ok = (got == expect);

    cout << (ok ? "[PASS] " : "[FAIL] ")
         << "s = \"" << s << "\""
         << "  expect: \"" << expect << "\""
         << "  actual: \"" << got << "\"" << endl;
}

int main() {
    check("3[a]2[bc]", "aaabcbc");                 // 示例 1
    check("3[a2[c]]", "accaccacc");                // 示例 2（嵌套）
    check("2[abc]3[cd]ef", "abcabccdcdcdef");      // 示例 3（括号外有字符）
    check("abc3[cd]xyz", "abccdcdcdxyz");          // 示例 4
    check("10[a]", "aaaaaaaaaa");                  // 多位数
    check("2[2[b]]", "bbbb");                      // 两层嵌套
    check("3[z]2[a2[b]c]", "zzzabbcabbc");         // 混合嵌套
    check("1[abc]", "abc");                        // 重复 1 次
    return 0;
}
