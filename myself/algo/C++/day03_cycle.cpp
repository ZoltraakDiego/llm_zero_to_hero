#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int val;
    ListNode* next;
    ListNode(int x, ListNode* node = nullptr) : val(x), next(node) {};
};

// ===== 141. 环形链表 =====
bool hasCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    // TODO: 写循环
    while(fast!=nullptr && fast->next!=nullptr){
        slow = slow->next;
        fast = fast->next->next;
        if(fast == slow){
            return true;
        }
    }

    return false;  // TODO
}

// ================= 测试代码 =================

// 建一条长度为 v.size() 的链表；pos >= 0 时把尾节点接回下标 pos 的节点
struct Built {
    ListNode* head = nullptr;
    ListNode* tail = nullptr;
    vector<ListNode*> nodes;
};

Built buildCycle(const vector<int>& v, int pos) {
    Built b;
    for (int x : v) {
        ListNode* n = new ListNode(x);
        b.nodes.push_back(n);
        if (b.tail != nullptr) b.tail->next = n;
        else b.head = n;
        b.tail = n;
    }
    if (pos >= 0 && !b.nodes.empty()) b.tail->next = b.nodes[pos];
    return b;
}

void freeBuilt(Built& b) {
    if (b.tail != nullptr) b.tail->next = nullptr;  // 先拆环，否则释放时转不出来
    for (ListNode* n : b.nodes) delete n;
    b.nodes.clear();
    b.head = b.tail = nullptr;
}

void check(const vector<int>& in, int pos, bool expect) {
    Built b = buildCycle(in, pos);
    bool got = hasCycle(b.head);
    bool ok = (got == expect);

    cout << (ok ? "[PASS] " : "[FAIL] ") << "nodes = " << in.size()
         << ", pos = " << pos
         << "  expect: " << (expect ? "true" : "false")
         << "  actual: " << (got ? "true" : "false") << endl;

    freeBuilt(b);
}

int main() {
    check({}, -1, false);              // 空链表
    check({1}, -1, false);             // 单节点无环
    check({1}, 0, true);               // 单节点自环
    check({1, 2, 3, 4, 5}, -1, false); // 无环
    check({3, 2, 0, -4}, 1, true);     // 力扣示例 1
    check({1, 2}, 0, true);            // 力扣示例 2
    check({1, 2, 3, 4, 5}, 0, true);   // 环入口在头
    check({1, 2, 3, 4, 5}, 4, true);   // 尾节点指回自己
    return 0;
}
