#include <iostream>
#include <vector>
using namespace std;


struct ListNode
{
    int val;
    ListNode *next;
    ListNode(int x, ListNode *node = nullptr) : val(x), next(node) {};
};

ListNode *reverseList(ListNode *head);

ListNode *reverseList(ListNode *head){
    ListNode* pre = nullptr;
    ListNode* cur = head;
    while(cur!=nullptr){
        ListNode* nxt = cur->next;
        cur->next = pre;
        pre = cur;
        cur = nxt;
    }
    return pre;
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

void check(const vector<int>& in, const vector<int>& expect) {
    ListNode* head = reverseList(build(in));

    // 先收结果，再打印，避免 use-after-free
    vector<int> got;
    for (ListNode* p = head; p != nullptr; p = p->next) got.push_back(p->val);

    bool ok = (got == expect);
    cout << (ok ? "[PASS] " : "[FAIL] ");

    ListNode* a = build(in);
    cout << "in: ";
    printList(a);
    freeList(a);

    ListNode* e = build(expect);
    cout << "  expect: ";
    printList(e);
    freeList(e);

    ListNode* g = build(got);
    cout << "  actual: ";
    printList(g);
    freeList(g);
    cout << endl;

    freeList(head);
}

int main() {
    check({}, {});
    check({1}, {1});
    check({1, 2}, {2, 1});
    check({1, 2, 3, 4, 5}, {5, 4, 3, 2, 1});
    check({1, 1, 2}, {2, 1, 1});   // 有重复值也不能出事
    return 0;
}