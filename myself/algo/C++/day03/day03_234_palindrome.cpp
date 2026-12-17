#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int val;
    ListNode* next;
    ListNode(int x, ListNode* node = nullptr) : val(x), next(node) {};
};

ListNode* reverseChain(ListNode* head);
ListNode* findMid(ListNode* head);

ListNode *findMid(ListNode *head){
    ListNode* fast = head;
    ListNode* slow = head;

    while(fast != nullptr && fast->next != nullptr && fast->next->next != nullptr){
        fast = fast->next->next;
        slow = slow->next;
    }
    return slow;
}

ListNode *reverseChain(ListNode *head){
    ListNode* cur = head;
    ListNode* pre = nullptr;

    while(cur != nullptr){
        ListNode* nxt = cur->next;
        cur->next = pre;
        pre = cur;
        cur = nxt;
    }
    return pre;
}

    // ===== 234. 回文链表 =====
    bool isPalindrome(ListNode *head)
{
    // 提示：找中点（左中点）→ 反转后半段 → 从两头往中间比
    if(head == nullptr){return true;}
    ListNode* mid = findMid(head);
    ListNode* next_head = mid->next;
    mid->next = nullptr;
    ListNode* reverse_head = reverseChain(next_head);

    while(reverse_head != nullptr){
        if(reverse_head->val != head->val){
            return false;
        }
        reverse_head = reverse_head->next;
        head = head->next;
    }

    return true;  // TODO
}

// ================= 测试代码 =================

struct Built {
    ListNode* head = nullptr;
    vector<ListNode*> nodes;   // 反转会改 next，释放按原始节点表逐个 delete
};

Built build(const vector<int>& v) {
    Built b;
    ListNode* tail = nullptr;
    for (int x : v) {
        ListNode* n = new ListNode(x);
        if (tail != nullptr) tail->next = n;
        else b.head = n;
        b.nodes.push_back(n);
        tail = n;
    }
    return b;
}

void freeBuilt(Built& b) {
    for (ListNode* n : b.nodes) delete n;
    b.nodes.clear();
    b.head = nullptr;
}

void check(const vector<int>& in, bool expect) {
    Built b = build(in);
    bool got = isPalindrome(b.head);

    bool ok = (got == expect);
    cout << (ok ? "[PASS] " : "[FAIL] ") << "n = " << in.size()
         << "  expect: " << (expect ? "true" : "false")
         << "  actual: " << (got ? "true" : "false") << endl;

    freeBuilt(b);
}

int main() {
    check({}, true);              // 空链表
    check({1}, true);             // 单节点
    check({1, 2}, false);         // 两节点不等
    check({1, 1}, true);          // 两节点相等
    check({1, 2, 1}, true);       // 奇数回文
    check({1, 2, 2, 1}, true);    // 偶数回文
    check({1, 2, 3, 1}, false);   // 偶数，中间两个不同
    check({1, 1, 2, 1}, false);   // 偶数，中点对不上
    check({1, 2, 3, 2, 1}, true); // 长一点的回文
    return 0;
}
