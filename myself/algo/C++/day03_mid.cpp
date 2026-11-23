#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int val;
    ListNode* next;
    ListNode(int x, ListNode* node = nullptr) : val(x), next(node) {};
};

// ===== 876. 链表的中间结点 =====
// 约定：偶数个节点时返回「第二个中间节点」
ListNode* middleNode(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    // TODO: 填循环条件
    while (fast != nullptr && fast->next != nullptr) { // 如果要取第一个中点而不是第二个中点的话就加一个 fast->next->next != nullptr即可
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;  // TODO: 返回值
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

void check(const vector<int>& in, int expectVal) {
    ListNode* head = build(in);
    ListNode* mid = middleNode(head);

    bool ok = (mid != nullptr && mid->val == expectVal);
    cout << (ok ? "[PASS] " : "[FAIL] ");

    ListNode* a = build(in);
    cout << "in: ";
    printList(a);
    freeList(a);

    cout << "  expect middle: " << expectVal << "  actual: ";
    if (mid == nullptr) cout << "nullptr";
    else cout << mid->val;
    cout << endl;

    freeList(head);
}

int main() {
    check({1, 2, 3, 4, 5}, 3);   // 奇数个
    check({1, 2, 3, 4}, 3);      // 偶数个：第二个中间节点
    check({1}, 1);               // 单节点
    check({1, 2}, 2);            // 两节点
    return 0;
}
