#include <iostream>
#include <vector>
using namespace std;

struct ListNode
{
    int val;
    ListNode *next;
    ListNode(int x, ListNode *node = nullptr) : val(x), next(node) {};
};

ListNode *reverseRange(ListNode *head, ListNode *end)
{
    ListNode *cur = head;
    ListNode *pre = nullptr;
    while (cur != end)
    {
        ListNode *nxt = cur->next;
        cur->next = pre;
        pre = cur;
        cur = nxt;
    }
    return pre;
}

// ===== 25. K 个一组翻转链表 =====
ListNode *reverseKGroup(ListNode *head, int k)
{
    // 第一步：从 head 往后数 k 个，停在「下一组的开头」
    //         中途遇到 nullptr → 不够 k 个，直接 return head

    ListNode dummy = ListNode(0, head);
    ListNode *prev = &dummy;

    // 第二步：反转 [head, 下一组开头) 这一段，返回新的头
    //         注意和 206 的差别：循环到「下一组开头」就停，不能碰它

    for (int i = 0; i < k; i++)
    {
        if (prev == nullptr)
            return head;

        prev = prev->next;
    }
    if (prev == nullptr)
        return head;

    ListNode* next_head = prev->next;
    ListNode *new_head = reverseRange(head, prev->next);

    // 第三步：原来的 head 现在是这一组的尾巴
    //         head->next = reverseKGroup(下一组开头, k)
    head->next = reverseKGroup(next_head, k);

    return new_head; // TODO
}

// ================= 测试代码 =================

ListNode *build(const vector<int> &v)
{
    ListNode dummy(0);
    ListNode *tail = &dummy;
    for (int x : v)
    {
        tail->next = new ListNode(x);
        tail = tail->next;
    }
    return dummy.next;
}

void printList(ListNode *head)
{
    if (head == nullptr)
    {
        cout << "[]";
        return;
    }
    cout << "[";
    for (ListNode *p = head; p != nullptr; p = p->next)
    {
        cout << p->val;
        if (p->next != nullptr)
            cout << " -> ";
    }
    cout << "]";
}

void freeList(ListNode *head)
{
    while (head != nullptr)
    {
        ListNode *nxt = head->next;
        delete head;
        head = nxt;
    }
}

void check(const vector<int> &in, int k, const vector<int> &expect)
{
    ListNode *head = reverseKGroup(build(in), k);

    vector<int> got;
    for (ListNode *p = head; p != nullptr; p = p->next)
        got.push_back(p->val);

    bool ok = (got == expect);
    cout << (ok ? "[PASS] " : "[FAIL] ") << "k = " << k << "  ";

    ListNode *a = build(in);
    cout << "in: ";
    printList(a);
    freeList(a);

    ListNode *e = build(expect);
    cout << "  expect: ";
    printList(e);
    freeList(e);

    ListNode *g = build(got);
    cout << "  actual: ";
    printList(g);
    freeList(g);
    cout << endl;

    freeList(head);
}

int main()
{
    check({}, 2, {});                           // 空链表
    check({1}, 1, {1});                         // 单节点
    check({1, 2, 3, 4, 5}, 1, {1, 2, 3, 4, 5}); // k=1 等于不翻转
    check({1, 2, 3, 4, 5}, 2, {2, 1, 4, 3, 5}); // 力扣示例 1
    check({1, 2, 3, 4, 5}, 3, {3, 2, 1, 4, 5}); // 力扣示例 2
    check({1, 2, 3, 4}, 4, {4, 3, 2, 1});       // 整条正好一组
    check({1, 2, 3}, 1, {1, 2, 3});             // k=1 短链
    check({1, 2, 3, 4, 5}, 5, {5, 4, 3, 2, 1}); // k=长度
    return 0;
}
