#include <iostream>
#include <vector>

using namespace std;

struct ListNode
{
    int val;
    ListNode* next;
    ListNode(int x,ListNode* node=nullptr) : val(x), next(node) {};
};

ListNode* removeElements(ListNode* head, int tar){
    ListNode dummy = ListNode(0,head);
    ListNode* pre = &dummy;
    ListNode* cur = head;
    while(cur != nullptr){
        if(cur->val==tar){
            pre->next = cur->next;
        }
        else{
            pre = cur;
        }
        cur = cur->next;
    }
    return dummy.next;
}

ListNode *removeElementsWithSinglePtr(ListNode *head, int tar){
    ListNode dummy = ListNode(0, head);
    ListNode* cur = &dummy;
    while(cur->next != nullptr){
        if(cur->next->val == tar){
            cur->next = cur->next->next;
        }
        else{
            cur = cur->next;
        }
    }
    return dummy.next;
}

    // ================= 测试代码 =================

    ListNode *build(const vector<int> &v)
{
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

using RemoveFn = ListNode* (*)(ListNode*, int);

void check(RemoveFn fn, const char* name, const vector<int>& in, int tar, const vector<int>& expect) {
    ListNode* head = fn(build(in), tar);

    // 把结果收集出来，先存再释放，避免 use-after-free
    vector<int> got;
    for (ListNode* p = head; p != nullptr; p = p->next) got.push_back(p->val);

    bool ok = (got == expect);
    cout << (ok ? "[PASS] " : "[FAIL] ") << name << " tar = " << tar << "  ";

    // 打印时用刚才的输入重建一下做对照，免得打印已释放的链表
    ListNode* shown = build(in);
    cout << "input: ";
    printList(shown);
    freeList(shown);

    cout << "  expect: ";
    ListNode* e = build(expect);
    printList(e);
    freeList(e);

    cout << "  actual: ";
    ListNode* g = build(got);
    printList(g);
    freeList(g);
    cout << endl;

    freeList(head);
}

int main() {
    struct Case {
        vector<int> in;
        int tar;
        vector<int> expect;
    };
    vector<Case> cases = {
        {{1, 2, 2, 3}, 2, {1, 3}},   // 连续目标值
        {{2, 2}, 2, {}},             // 整个链表都删
        {{1, 2, 3}, 4, {1, 2, 3}},   // 目标值不存在
        {{}, 1, {}},                 // 空链表
        {{2, 1, 2}, 2, {1}},         // 头尾都删
        {{7}, 7, {}},                // 单节点且要删
    };

    for (const auto& c : cases) {
        check(removeElements, "双指针", c.in, c.tar, c.expect);
        check(removeElementsWithSinglePtr, "单指针", c.in, c.tar, c.expect);
    }

    return 0;
}