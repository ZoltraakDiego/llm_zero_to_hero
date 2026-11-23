#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int val;
    ListNode *next;
    ListNode(int x, ListNode *node = nullptr) : val(x), next(node) {};
};

ListNode *mergeTwoLists(ListNode *list1, ListNode *list2);
ListNode *mergeTwoListsWithIter(ListNode *list1, ListNode *list2);

ListNode *mergeTwoLists(ListNode *list1, ListNode *list2){
    if(list1 == nullptr){return list2;}
    if(list2 == nullptr){return list1;}

    if(list1->val > list2->val){
        ListNode* l2_n = list2->next;
        list2->next = mergeTwoLists(l2_n, list1);
        return list2;
    }
    else{
        ListNode *l1_n = list1->next;
        list1->next = mergeTwoLists(l1_n, list2);
        return list1;
    }
}

/*
 * ===== 2026-11-21 递归 -> 迭代 手记（力扣 21. 合并两个有序链表）=====
 *
 * 【困惑】while 循环退出之后，剩下那段怎么办？
 *   我一开始以为这事跟「短段」有关，其实不是。
 *   循环退出的真正原因是「其中一条先被取空」，不是「短的那条空了」：
 *       {5} vs {1,2,3}  —— {5} 一开始更短，但它一直没被取走，
 *                          最后剩下来的恰恰是 list1 = [5]。
 *   所以退出时手上是两张牌：一张必定 nullptr，另一张「可能」还有货。
 *   要做的就是：把还有货的那张，整个挂到 tail 后面。
 *
 *   对照递归版：if(list1 == nullptr){return list2;}
 *   这行的意思不是「返回 list2 的头」，而是「剩下的答案就是 list2 整条」。
 *   翻译成迭代 = 「把 list2 接到 tail 后面」，不用一个节点一个节点地走。
 *   为什么能整段挂？因为每一步都取较小者，所以已接好的那段 <= 剩下所有节点；
 *   而剩下的那段本来就有序，它天然就是答案的尾巴。
 *
 * 【犯的错】这一行曾经写成：
 *       tail->next = list1 ? nullptr : list2;     // 错！
 *   把 Python 和 C++ 的三目操作数顺序搞混了：
 *       Python:  V if C else W      —— 值在前，条件夹在中间
 *       C++:     C ? V : W          —— 条件在最前面，两个值在后面
 *   翻回 Python 念一遍：None if list1 else list2
 *       —— 「list1 非空就取 null」—— 荒谬，当场就能发现。
 *   真实后果：跑到 check({5}, {1,2,3}) 时 list1=[5]、list2=nullptr，
 *       走 nullptr 分支，5 被丢掉，结果变成 [1,2,3]。
 *   而且编译器不报错：nullptr 能隐式转成 ListNode*，类型对得上。
 *       三目「两边类型对得上」≠「逻辑对得上」，只有跑测试才暴露。
 *
 * 【正确写法】
 *       tail->next = list1 ? list1 : list2;
 *   啰嗦版：(list1 != nullptr) ? list1 : list2
 *   C++ 没有 Kotlin 的 ?: / C# 的 ?? 这种空值合并运算符，
 *   只能写 a ? a : b，同一个变量名写两遍 —— 这是标准写法，不用怀疑。
 *
 * 【自检办法】写完翻回 Python 念一遍：
 *       list1 ? nullptr : list2  ->  None if list1 else list2  -> 错
 *       list1 ? list1   : list2  ->  list1 if list1 else list2 -> 对
 *
 * 【通用规律】递归转迭代的机械对应（206 反转链表同样适用）：
 *   递归里                       迭代里
 *   --------------------------   ----------------------------------
 *   每次调用变化的参数           循环变量
 *   递归调用之后还要做的那几行   循环体里的指针移动（最容易忘：
 *                                tail = tail->next / cur = nxt）
 *   base case / return           循环条件 + 循环结束后的收尾
 *   递归的返回值（后半段的头）   自己维护的 tail（前半段的尾）
 *
 *   递归是从后往前拼（最深的调用先返回最短的一截），
 *   迭代是从前往后拼（先接最小的，还不知道后面长什么样），
 *   所以迭代必须有个 tail 记住「已拼好那段的尾巴在哪」，
 *   而 dummy 解决的是「第一刀往哪缝」。
 *
 *   注意：只有「线性递归」（一次只调自己一次：链表/数组/阶乘/二分）
 *   能这样机械地转；树形递归（一次调两次以上：二叉树、快排、回溯）
 *   别硬转，要么上显式 stack，要么就保留递归。
 */
ListNode *mergeTwoListsWithIter(ListNode *list1, ListNode *list2){
    ListNode dummy = ListNode(0);
    ListNode* tail = &dummy;

    while(list1!=nullptr && list2!=nullptr){
        if(list1->val > list2->val){
            tail->next = list2;
            list2 = list2->next;
        }
        else{
            tail->next = list1;
            list1 = list1->next;
        }
        tail = tail->next;
    }
    tail->next = list1 ? list1 : list2;
    return dummy.next;
}

// ================= 测试代码 =================

ListNode* build(const vector<int>& v) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int x : v) {
        tail->next = new ListNode(x);
        tail = tail->next;
    }
    return dummy.next;
}

void printList(ListNode* head) {
    if (head == nullptr) {
        cout << "[]";
        return;
    }
    cout << "[";
    for (ListNode* p = head; p != nullptr; p = p->next) {
        cout << p->val;
        if (p->next != nullptr) cout << " -> ";
    }
    cout << "]";
}

void freeList(ListNode* head) {
    while (head != nullptr) {
        ListNode* nxt = head->next;
        delete head;
        head = nxt;
    }
}

// 结果可能成环，收的时候加上限保护
vector<int> collect(ListNode* head, bool& cycle) {
    vector<int> got;
    cycle = false;
    for (ListNode* p = head; p != nullptr; p = p->next) {
        if (got.size() > 100) { cycle = true; break; }
        got.push_back(p->val);
    }
    return got;
}

using MergeFn = ListNode* (*)(ListNode*, ListNode*);

void printVec(const vector<int>& v) {
    cout << "[";
    for (size_t i = 0; i < v.size(); ++i) {
        if (i) cout << " -> ";
        cout << v[i];
    }
    cout << "]";
}

// 跑一个版本：建表 -> 调用 -> 收结果 -> 释放
// 成环时不能 freeList（会无限循环），交给进程退出回收
vector<int> runOnce(MergeFn fn, const vector<int>& a, const vector<int>& b, bool& cycle) {
    ListNode* head = fn(build(a), build(b));
    vector<int> got = collect(head, cycle);
    if (!cycle) freeList(head);
    return got;
}

// 对拍：同一组输入同时喂给递归版和迭代版
//   okRec / okIter —— 各自的结果和 expect 比
//   agree          —— 两个版本彼此是否一致（防止两边错得一模一样时漏掉）
bool check(const vector<int>& a, const vector<int>& b, const vector<int>& expect) {
    bool cRec = false, cIter = false;
    vector<int> gotRec  = runOnce(mergeTwoLists,         a, b, cRec);
    vector<int> gotIter = runOnce(mergeTwoListsWithIter, a, b, cIter);

    bool okRec  = (!cRec  && gotRec  == expect);
    bool okIter = (!cIter && gotIter == expect);
    bool agree  = (gotRec == gotIter) && (cRec == cIter);

    bool allOk = okRec && okIter && agree;
    cout << (allOk ? "[PASS] " : "[FAIL] ");
    cout << "l1: "; printVec(a);
    cout << "  l2: "; printVec(b);
    cout << "  expect: "; printVec(expect);
    cout << endl;

    cout << "       rec  " << (okRec ? "PASS" : "FAIL") << " "; printVec(gotRec);
    if (cRec) cout << " (cycle)";
    cout << "   iter " << (okIter ? "PASS" : "FAIL") << " "; printVec(gotIter);
    if (cIter) cout << " (cycle)";
    cout << "   diff: " << (agree ? "same" : "MISMATCH <<<");
    cout << endl;

    return allOk;
}

int main() {
    struct Case {
        vector<int> a;
        vector<int> b;
        vector<int> expect;
    };
    vector<Case> cases = {
        {{1, 3}, {2, 4}, {1, 2, 3, 4}},
        {{}, {}, {}},
        {{}, {0}, {0}},
        {{5}, {1, 2, 3}, {1, 2, 3, 5}},               // 短链先耗尽不是判据：剩的是 list1
        {{1, 1}, {1}, {1, 1, 1}},                     // list1 内部有重复
        {{1, 2, 3}, {1, 2, 3}, {1, 1, 2, 2, 3, 3}},
        {{-3, -1}, {-2, 0, 5}, {-3, -2, -1, 0, 5}},   // 负数
    };

    int pass = 0;
    for (const auto& c : cases) {
        if (check(c.a, c.b, c.expect)) ++pass;
    }

    cout << endl;
    cout << "passed " << pass << "/" << cases.size();
    if (pass == (int)cases.size()) cout << "  |  rec and iter agree on all cases";
    cout << endl;

    return pass == (int)cases.size() ? 0 : 1;
}
