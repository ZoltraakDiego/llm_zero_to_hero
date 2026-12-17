#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int val;
    ListNode* next;
    ListNode(int x, ListNode* node = nullptr) : val(x), next(node) {};
};

// Day 02 的合并模板，这里直接拿来用
ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {
    if (l1 == nullptr) return l2;
    if (l2 == nullptr) return l1;
    if (l1->val <= l2->val) {
        l1->next = mergeTwoLists(l1->next, l2);
        return l1;
    } else {
        l2->next = mergeTwoLists(l1, l2->next);
        return l2;
    }
}

ListNode* findMid(ListNode* head){
    ListNode* fast = head;
    ListNode* slow = head;

    while(fast!=nullptr &&
    fast->next!=nullptr &&
    fast->next->next!=nullptr){
        fast = fast->next->next;
        slow = slow->next;
    }
    return slow;
}

// ===== 148. 排序链表 =====
ListNode* sortList(ListNode* head) {
    // 1. 递归出口：空链 / 单节点
    if(head==nullptr || head->next==nullptr)return head;

    // 2. 找左中点，切成两半（关键：必须切断）
    ListNode* leftMid = findMid(head);
    ListNode* secHead = leftMid->next;
    leftMid->next = nullptr;

    // 3. 两半分别排序
    ListNode* l1 = sortList(head);
    ListNode* l2 = sortList(secHead);

    // 4. 合并
    ListNode* new_head = mergeTwoLists(l1,l2);

    return new_head;  // TODO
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
    ListNode* head = sortList(build(in));

    vector<int> got;
    for (ListNode* p = head; p != nullptr; p = p->next) got.push_back(p->val);

    bool ok = (got == expect);
    cout << (ok ? "[PASS] " : "[FAIL] ") << "n = " << in.size() << "  ";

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
    check({}, {});                       // 空链表
    check({1}, {1});                     // 单节点
    check({2, 1}, {1, 2});               // 两个节点
    check({4, 2, 1, 3}, {1, 2, 3, 4});   // 力扣示例 1
    check({-1, 5, 3, 4, 0}, {-1, 0, 3, 4, 5});  // 力扣示例 2
    check({1, 1, 1}, {1, 1, 1});         // 全相等
    check({3, 2, 1}, {1, 2, 3});         // 逆序
    check({5, 4, 3, 2, 1}, {1, 2, 3, 4, 5});    // 长逆序
    return 0;
}
