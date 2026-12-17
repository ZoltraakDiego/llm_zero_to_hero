#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int val;
    ListNode* next;
    ListNode(int x, ListNode* node = nullptr) : val(x), next(node) {};
};

// ===== 19. 删除链表的倒数第 N 个结点 =====
ListNode* removeNthFromEnd(ListNode* head, int n) {
    ListNode dummy(0, head);
    ListNode* fast = &dummy;
    ListNode* slow = &dummy;

    // TODO 1：让 fast 和 slow 拉开 n 步的间距
    for(int i=0;i<n;i++){fast=fast->next;}

    // TODO 2：两个一起走，直到……
    while(fast->next!=nullptr){
        slow = slow->next;
        fast = fast->next;
    }

    // TODO 3：删除 slow 的下一个节点
    slow->next = slow->next->next;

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

void check(const vector<int>& in, int n, const vector<int>& expect) {
    ListNode* head = removeNthFromEnd(build(in), n);

    vector<int> got;
    for (ListNode* p = head; p != nullptr; p = p->next) got.push_back(p->val);

    bool ok = (got == expect);
    cout << (ok ? "[PASS] " : "[FAIL] ") << "n = " << n << "  ";

    ListNode* a = build(in);
    cout << "in: "; printList(a); freeList(a);

    ListNode* e = build(expect);
    cout << "  expect: "; printList(e); freeList(e);

    ListNode* g = build(got);
    cout << "  actual: "; printList(g); freeList(g);
    cout << endl;

    freeList(head);
}

int main() {
    check({1, 2, 3, 4, 5}, 2, {1, 2, 3, 5});   // 力扣示例 1
    check({1}, 1, {});                          // 删成空
    check({1, 2}, 1, {1});                      // 删尾
    check({1, 2}, 2, {2});                      // 删头
    check({1, 2, 3, 4, 5}, 1, {1, 2, 3, 4});    // 删尾（长链）
    check({1, 2, 3, 4, 5}, 5, {2, 3, 4, 5});    // 删头（长链）
    return 0;
}
