#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int val;
    ListNode* next;
    ListNode(int x, ListNode* node = nullptr) : val(x), next(node) {};
};

// ===== 24. 两两交换链表中的节点 =====
//
// 三次尝试记录（v1 / v2 是错的，保留下来做对照）
//
// 【v1】把 prev 当成了「下一对的第一个节点」
//     prev = b->next;        // prev 改成 3，丢了「本对前驱」的身份
//     b->next = a;           // 2 -> 1
//     a->next = prev->next;  // prev 已是 3，这句变成 1 -> 4
//   两处错：
//     ① prev 还要负责 prev->next = b，被提前改写了
//     ② b 从头到尾没被接回链上（漏了 prev->next = b）
//   推演 [1,2,3,4]：dummy -> 1 -> 4，2 和 3 全丢
//
// 【v2】两条边接对了，但漏了一条、顺序错一处
//     a->next = b->next;
//     b->next = a;
//     prev = a;              // 少了 prev->next = b，而且 prev 提前改了
//   漏掉 prev->next = b：链头永远还指着 a，b 成了孤儿
//   推演 [1,2,3,4]：dummy -> 1 -> 3，2 和 4 全丢
//
// 【v3】正确。四行各自覆盖一个指针，原则：
//   **每个值在被覆盖之前，所有读它的地方都已经读完了**
//     a->next = b->next;   // ① 读 b->next（此刻还没被改）
//     b->next = a;         // ② 覆盖 b->next（① 已用完）
//     prev->next = b;      // ③ 读 prev
//     prev = a;            // ④ 覆盖 prev（③ 已用完）
//
ListNode* swapPairs(ListNode* head) {
    ListNode dummy(0, head);
    ListNode* prev = &dummy;   // prev = 「还没处理的那部分」的前一个节点

    // 循环条件：prev 后面至少还得有两个节点，才凑得出一对
    while (prev->next != nullptr && prev->next->next != nullptr) {
        ListNode* a = prev->next;
        ListNode* b = a->next;

        a->next = b->next;
        b->next = a;
        prev->next = b;
        prev = a;              // a 成了这一对的尾巴 = 下一对的前驱
    }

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

void check(const vector<int>& in, const vector<int>& expect) {
    ListNode* head = swapPairs(build(in));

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
    check({}, {});                    // 空链表
    check({1}, {1});                  // 单节点，无对可换
    check({1, 2}, {2, 1});            // 一整对
    check({1, 2, 3}, {2, 1, 3});      // 末尾单出来
    check({1, 2, 3, 4}, {2, 1, 4, 3});
    check({1, 2, 3, 4, 5}, {2, 1, 4, 3, 5});
    return 0;
}
