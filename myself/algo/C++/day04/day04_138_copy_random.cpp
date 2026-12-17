#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
using namespace std;

struct Node
{
    int val;
    Node* next;
    Node* random;
    Node(int x) : val(x), next(nullptr), random(nullptr) {}
};

// ===== 138. 随机链表的复制 =====
// 返回一条全新的链表：结构和原链表完全一致，但所有节点都是新建的
Node* copyRandomList(Node* head) {
    if (head == nullptr) return nullptr;
    unordered_map<Node*,Node*> hashmap;

    // 第一遍：复制每个节点，建立「原节点 → 新节点」的映射
    //         （random 指向的新节点可能还没建，所以先只建节点）
    for (Node *ptr = head; ptr != nullptr; ptr = ptr->next)
    {
        hashmap[ptr] = new Node(ptr->val);
    }

    // 第二遍：用映射把新节点的 next 和 random 接好
    //
    // ⚠️ 易错点：这里的 p->next / p->random 可能是 nullptr，
    //    而 unordered_map 的 operator[] 语义是「键不存在就【插入】一个默认值」。
    //    所以 hashmap[p->next] 在 p->next 为空时，会往表里塞一条
    //        { nullptr -> nullptr }
    //    的"幽灵记录"。之所以结果没错，是因为默认值恰好就是 nullptr——歪打正着。
    //
    //    副作用：map 里多出一条你并不想要的记录，size() 会变大；
    //            如果值类型不是指针（比如 int 或结构体），这套写法立刻崩。
    //    结论：operator[] 适合"写"（键不存在时顺便建），不适合"读"。
    //          只想读的时候用 find() / count() / at()（at 查不到会抛 out_of_range）。
    for (Node* p = head; p != nullptr; p = p->next) {
        hashmap[p]->next = hashmap[p->next];
        hashmap[p]->random = hashmap[p->random];
    }

    return hashmap[head];
}

// ============ 更好的写法（留作对照，两个版本） ============
//
// 【写法 A】惰性建节点 + find()：一个 lambda 表达"空就返回空"，
//            顺便把两遍扫描压成一遍（random 指向前面的节点时直接取现成的）。
//            全程没有 operator[] 读，不会产生幽灵记录。
//
// Node* copyRandomList(Node* head) {
//     unordered_map<Node*, Node*> mp;
//     auto get = [&](Node* n) -> Node* {
//         if (n == nullptr) return nullptr;          // 空就返回空，短路
//         auto it = mp.find(n);
//         if (it != mp.end()) return it->second;     // 已经建过
//         return mp[n] = new Node(n->val);           // 这里的 [] 是"写"，合理
//     };
//     for (Node* p = head; p != nullptr; p = p->next) {
//         get(p)->next   = get(p->next);
//         get(p)->random = get(p->random);
//     }
//     return get(head);
// }
//
// 【写法 B】O(1) 额外空间：把拷贝节点编织进原链表，用 random->next 定位对应拷贝。
//   A -> B -> C   先变成   A -> A' -> B -> B' -> C -> C'
//   于是 p->random 的拷贝节点就是 p->random->next，不需要哈希表。
//   三步（自己补完）：
//     1) 插入：先 nxt = p->next 存住下一个原节点，再 p->next = cp, cp->next = nxt；
//     2) 填 random：cp->random = p->random ? p->random->next : nullptr，
//        遍历步长是 p = p->next->next；
//     3) 拆链：先存 cp->next 得到的下一个原节点，断开 p->next 和 cp->next，
//        否则会把后半段链表弄丢。

// ================= 测试代码 =================

// vals: 每个节点的值
// ridx: 每个节点 random 指向的下标，-1 表示 nullptr
Node* build(const vector<int>& vals, const vector<int>& ridx) {
    vector<Node*> nodes;
    for (int v : vals) nodes.push_back(new Node(v));

    for (int i = 0; i < (int)nodes.size(); i++) {
        if (i + 1 < (int)nodes.size()) nodes[i]->next = nodes[i + 1];
        if (ridx[i] >= 0) nodes[i]->random = nodes[ridx[i]];
    }
    return nodes.empty() ? nullptr : nodes[0];
}

void freeList(Node* head) {
    while (head != nullptr) {
        Node* nxt = head->next;
        delete head;
        head = nxt;
    }
}

void check(const vector<int>& vals, const vector<int>& ridx) {
    Node* orig = build(vals, ridx);
    Node* copy = copyRandomList(orig);

    vector<Node*> a, b;
    for (Node* p = orig; p != nullptr; p = p->next) a.push_back(p);
    for (Node* p = copy; p != nullptr; p = p->next) b.push_back(p);

    bool ok = (a.size() == b.size());
    string reason = ok ? "" : "长度不同";

    if (ok) {
        unordered_map<Node*, int> idxA, idxB;
        for (int i = 0; i < (int)a.size(); i++) idxA[a[i]] = i;
        for (int i = 0; i < (int)b.size(); i++) idxB[b[i]] = i;

        for (int i = 0; i < (int)a.size(); i++) {
            if (a[i]->val != b[i]->val) { ok = false; reason = "val 不同"; break; }
            if (a[i] == b[i]) { ok = false; reason = "节点地址相同，不是深拷贝"; break; }
            int ra = a[i]->random ? idxA[a[i]->random] : -1;
            int rb = b[i]->random ? idxB[b[i]->random] : -1;
            if (ra != rb) { ok = false; reason = "random 指向不同"; break; }
        }
    }

    cout << (ok ? "[PASS] " : "[FAIL] ") << "n = " << vals.size();
    if (!ok) cout << "  (" << reason << ")";
    else {
        cout << "  结构: ";
        for (int i = 0; i < (int)vals.size(); i++) {
            cout << vals[i] << "(" << (ridx[i] >= 0 ? to_string(ridx[i]) : "null") << ")";
            if (i + 1 < (int)vals.size()) cout << " -> ";
        }
    }
    cout << endl;

    freeList(orig);
    freeList(copy);
}

int main() {
    check({}, {});                                     // 空链表
    check({7}, {-1});                                  // 单节点，random 为空
    check({5}, {0});                                   // 单节点，random 指向自己
    check({7, 13}, {-1, 0});                           // 两节点
    check({1, 2, 3}, {2, 0, 1});                       // 三个节点，random 都不为空
    check({7, 13, 11, 10, 1}, {-1, 0, 4, 2, 0});       // 力扣示例
    return 0;
}
