#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int val;
    ListNode* next;
    ListNode(int x, ListNode* node = nullptr) : val(x), next(node) {};
};

// ===== 142. 环形链表 II =====
// 返回环的入口节点；无环返回 nullptr
ListNode* detectCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;
    ListNode* ptr2 = nullptr;

    // TODO 第一阶段：找相遇点（循环条件与 141 相同）
    while(fast!=nullptr && fast->next!=nullptr){
        slow = slow->next;
        fast = fast->next->next;
        if(slow == fast){
            ptr2 = slow;
            break;
        }
    }

    if(ptr2 == nullptr){return nullptr;} // 需要处理如果没有环的情况

    // TODO 第二阶段：一个从 head 出发，一个从相遇点出发，各走一步
    ListNode* ptr1 = head;
    while(ptr1 != ptr2){
        ptr1 = ptr1->next;
        ptr2 = ptr2->next;
    }

    return ptr1;  // TODO
}

// ================= 测试代码 =================

// pos = 环入口下标，-1 表示无环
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
    if (b.tail != nullptr) b.tail->next = nullptr;  // 先拆环
    for (ListNode* n : b.nodes) delete n;
    b.nodes.clear();
    b.head = b.tail = nullptr;
}

void check(const vector<int>& in, int pos) {
    Built b = buildCycle(in, pos);
    ListNode* got = detectCycle(b.head);
    ListNode* expect = (pos >= 0) ? b.nodes[pos] : nullptr;

    // 比的是节点身份，不是值
    bool ok = (got == expect);

    cout << (ok ? "[PASS] " : "[FAIL] ")
         << "nodes = " << in.size() << ", pos = " << pos
         << "  expect: ";
    if (expect == nullptr) cout << "nullptr";
    else cout << expect->val << " (index " << pos << ")";
    cout << "  actual: ";
    if (got == nullptr) cout << "nullptr";
    else cout << got->val;
    cout << endl;

    freeBuilt(b);
}

int main() {
    check({}, -1);                 // 空链表
    check({1}, -1);                // 单节点无环
    check({1}, 0);                 // 单节点自环
    check({1, 2, 3, 4, 5}, -1);    // 无环
    check({3, 2, 0, -4}, 1);       // 力扣示例：入口是 -4 指向的 2
    check({1, 2}, 0);              // 入口在头
    check({1, 2, 3, 4, 5}, 0);     // 整条成环
    check({1, 2, 3, 4, 5}, 4);     // 尾指回自己
    return 0;
}
