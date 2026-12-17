#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
using namespace std;

// ===== 146. LRU 缓存 =====
//
// 需求：get / put 都是 O(1)
//   - 哈希表：O(1) 查找，但没有「谁最久没用」的顺序
//   - 双向链表：有顺序（头=最近用，尾=最久没用），但查找 O(n)
//   - 合起来：map 存 key → 节点地址，链表维护顺序
//
// 节点同时存 key 和 val：淘汰尾节点时要用 key 去 map 里删记录。

struct DListNode {
    int key, val;
    DListNode* prev;
    DListNode* next;
    DListNode(int k, int v) : key(k), val(v), prev(nullptr), next(nullptr) {}
};

class LRUCache {
public:
    LRUCache(int capacity) {
        cap = capacity;
        // TODO 1：建两个哨兵，连成一个空的双向链表
        //         head <-> tail
        head = new DListNode(0, 0);
        tail = new DListNode(0, 0);
        head->next = tail;
        tail->prev = head;
        tail->next = nullptr;
        head->prev = nullptr;
    }

    int get(int key) {
        // TODO 2：查 map
        //         命中 → 把这个节点挪到头部 → 返回 val
        //         未命中 → -1
        auto it = mp.find(key);
        if(it != mp.end()){
            DListNode* node = it->second;
            detach(node);
            insertFront(node);
            return node->val;
        }
        return -1;
    }

    void put(int key, int value) {
        // TODO 3：key 已存在 → 更新值 + 挪到头部
        //         key 不存在 → 建新节点插到头部
        //             如果超容量 → 删掉尾节点（注意同时从 map 里删）
        auto it = mp.find(key);
        if(it != mp.end()){
            DListNode* node = it->second;
            node->val = value;
            detach(node);
            insertFront(node);
        }
        else{
            DListNode* node = new DListNode(key,value);
            mp[key] = node;
            insertFront(node);
        }

        if((int)mp.size() > cap){
            DListNode* last = tail->prev;
            mp.erase(last->key);
            detach(last);
            delete last;
        }
    }

private:
    int cap;
    unordered_map<int, DListNode*> mp;
    DListNode* head;   // 哨兵：head->next 是最近使用的
    DListNode* tail;   // 哨兵：tail->prev 是最久未使用的

    // TODO 4：把节点从当前位置摘下（不释放）
    void detach(DListNode* node) {
        node->next->prev = node->prev;
        node->prev->next = node->next;
    }

    // TODO 5：把节点插到头部（head 之后）
    void insertFront(DListNode* node) {
        node->next = head->next;
        head->next->prev = node;
        node->prev = head;
        head->next = node;
    }
};

// ================= 测试代码 =================

void runCase(const char* title,
             int capacity,
             const vector<string>& ops,
             const vector<vector<int>>& args,
             const vector<int>& expect) {
    LRUCache cache(capacity);
    bool ok = true;

    cout << "== " << title << " (capacity = " << capacity << ")" << endl;
    for (int i = 0; i < (int)ops.size(); i++) {
        int got;
        string desc;

        if (ops[i] == "get") {
            got = cache.get(args[i][0]);
            desc = "get(" + to_string(args[i][0]) + ")";
        } else {
            cache.put(args[i][0], args[i][1]);
            got = -999;   // put 没有返回值，用哨兵值标记
            desc = "put(" + to_string(args[i][0]) + ", " + to_string(args[i][1]) + ")";
            cout << "   " << desc << endl;
            continue;
        }

        bool itemOk = (got == expect[i]);
        if (!itemOk) ok = false;
        cout << "   " << desc << " -> " << got
             << "  expect " << expect[i]
             << (itemOk ? "  ok" : "   <<< FAIL") << endl;
    }
    cout << (ok ? "   [PASS] " : "   [FAIL] ") << title << endl << endl;
}

int main() {
    // 力扣示例 1
    runCase("示例 1", 2,
        {"put", "put", "get", "put", "get", "put", "get", "get", "get"},
        {{1, 1}, {2, 2}, {1}, {3, 3}, {1}, {4, 4}, {1}, {3}, {4}},
        {-999, -999, 1, -999, -1, -999, -1, 3, 4});

    // 容量 1：每次 put 都要淘汰
    runCase("容量 1", 1,
        {"put", "get", "put", "get", "get"},
        {{1, 10}, {1}, {2, 20}, {1}, {2}},
        {-999, 10, -999, -1, 20});

    // 更新已存在的 key 不增加容量
    runCase("更新已有 key", 2,
        {"put", "put", "put", "get", "get"},
        {{1, 1}, {2, 2}, {1, 99}, {1}, {2}},
        {-999, -999, -999, 99, 2});

    // get 也要刷新「最近使用」
    runCase("get 刷新顺序", 2,
        {"put", "put", "get", "put", "get", "get"},
        {{1, 1}, {2, 2}, {1}, {3, 3}, {2}, {3}},
        {-999, -999, 1, -999, -1, 3});

    return 0;
}
