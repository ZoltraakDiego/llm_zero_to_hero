#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int val;
    ListNode* next;
    ListNode(int x, ListNode* node = nullptr) : val(x), next(node) {};
};

// ===== 160. 相交链表 =====
// 返回两条链的第一个公共节点；无交点返回 nullptr
ListNode* getIntersectionNode(ListNode* headA, ListNode* headB) {
    ListNode* p = headA;
    ListNode* q = headB;

    // TODO: 写循环
    while(q != p){
        p = p ? p->next : headB;
        q = q ? q->next : headA;
    }

    return q;  // TODO
}

// ================= 测试代码 =================

// joinA = 公共段在 A 中的起始下标，-1 表示两条链不相交
struct Built {
    ListNode* headA = nullptr;
    ListNode* headB = nullptr;
    ListNode* expect = nullptr;
    vector<ListNode*> nodesA;
    vector<ListNode*> nodesB;
};

Built buildIntersect(const vector<int>& va, const vector<int>& vb, int joinA) {
    Built b;

    ListNode* ta = nullptr;
    for (int x : va) {
        ListNode* n = new ListNode(x);
        if (ta != nullptr) ta->next = n;
        else b.headA = n;
        b.nodesA.push_back(n);
        ta = n;
    }

    ListNode* tb = nullptr;
    for (int x : vb) {
        ListNode* n = new ListNode(x);
        if (tb != nullptr) tb->next = n;
        else b.headB = n;
        b.nodesB.push_back(n);
        tb = n;
    }

    if (joinA >= 0 && tb != nullptr && joinA < (int)b.nodesA.size()) {
        tb->next = b.nodesA[joinA];   // B 的尾巴接进 A
        b.expect = b.nodesA[joinA];
    }

    return b;
}

void freeBuilt(Built& b) {
    for (ListNode* n : b.nodesA) delete n;
    for (ListNode* n : b.nodesB) delete n;
    b.nodesA.clear();
    b.nodesB.clear();
}

void check(const vector<int>& va, const vector<int>& vb, int joinA) {
    Built b = buildIntersect(va, vb, joinA);
    ListNode* got = getIntersectionNode(b.headA, b.headB);

    // 比的是节点身份，不是值
    bool ok = (got == b.expect);

    cout << (ok ? "[PASS] " : "[FAIL] ")
         << "A = " << va.size() << " 节点, B = " << vb.size() << " 节点, joinA = " << joinA
         << "  expect: ";
    if (b.expect == nullptr) cout << "nullptr";
    else cout << b.expect->val;
    cout << "  actual: ";
    if (got == nullptr) cout << "nullptr";
    else cout << got->val;
    cout << endl;

    freeBuilt(b);
}

int main() {
    check({4, 1, 8, 4, 5}, {5, 6, 1}, 2);   // 力扣示例 1，交点值 8
    check({1, 9, 1, 2, 4}, {3, 2, 4}, 3);   // 力扣示例 2，交点值 2
    check({2, 6, 4}, {1, 5}, -1);           // 无交点
    check({}, {1, 2}, -1);                  // A 为空
    check({1, 2, 3}, {}, -1);               // B 为空
    check({1}, {2}, -1);                    // 值不同、不相交
    check({1}, {2}, 0);                     // B 只有 2，接进 A 的头
    check({1, 2, 3}, {9, 9}, 2);            // 交点正好是 A 的尾巴
    return 0;
}
