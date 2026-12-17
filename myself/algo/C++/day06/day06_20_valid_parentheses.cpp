#include <iostream>
#include <string>
#include <stack>
#include <unordered_map>
using namespace std;

// ===== 20. 有效的括号 =====
// 目标：O(n) 时间 / O(n) 空间
//
// stack 五个动作（忘了就回来看）：
//   stack<char> st;   st.push(c);   st.top();   st.pop();   st.empty();
//   注意：pop() 没有返回值，先 top() 看，再 pop() 弹。
//
// 骨架：左括号入栈；右括号检查栈顶；扫完栈必须为空。
bool isValid(string s) {
    stack<char> st;
    unordered_map<char,char> hashmap;
    hashmap[')'] = '(';
    hashmap[']'] = '[';
    hashmap['}'] = '{';

    for (char c : s) {
        if (c == '(' || c == '[' || c == '{') {
            // TODO 1：左括号入栈
            st.push(c);

        } else {
            // TODO 2：右括号
            // 三种情况：
            //   1. 栈空 -> ?
            if(st.empty()){
                return false;}

            //   2. 栈顶不是对应的左括号 -> ?
            char stop = st.top();
            if(stop != hashmap[c]){
                return false;
            }
            //   3. 是对应的 -> ?
            // 对应关系：')' -> '('，']' -> '['，'}' -> '{'
            else{
                st.pop();
            }
            
        }
    }

    // TODO 3：扫完之后返回什么？
    if(st.empty())return true;
    return false;  // 占位，别忘改
}

// ================= 测试代码 =================

void check(string s, bool expect) {
    bool got = isValid(s);
    bool ok = (got == expect);

    cout << (ok ? "[PASS] " : "[FAIL] ")
         << "s = \"" << s << "\""
         << "  expect: " << (expect ? "true" : "false")
         << "  actual: " << (got ? "true" : "false") << endl;
}

int main() {
    check("()", true);                          // 示例 1
    check("()[]{}", true);                      // 示例 2
    check("(]", false);                         // 示例 3
    check("([])", true);                        // 嵌套
    check("([)]", false);                       // 交叉嵌套
    check("]", false);                          // 右括号 + 空栈
    check("(", false);                          // 左括号没闭合
    check("", true);                            // 空串（本地补充，力扣约束不含）
    check("(((((((((())))))))))", true);        // 深度嵌套
    check("(){}}{", false);                     // 中途多一个右括号
    return 0;
}
