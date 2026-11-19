#include <iostream>
using namespace std;

struct ListNode
{
    int val;
    ListNode * next;
    ListNode(int x): val(x), next(nullptr){}
    // ListNode(int x):{val=x; next=nullptr;} 跟这个写法的效果一样
    /*
    上面的是直接初始化，然后函数体就不用动了，开销较小
    下面的是先默认初始化之后再赋值
    注意初始化顺序需要跟结构体的声明顺序一致
    */
};

void printList(ListNode* head);
void freeList(ListNode* head);

void printList(ListNode* head){
    while(head != nullptr){ // 这里需要注意是head不等于空，如果head->next的话会漏掉最后一个
        cout << head->val << endl;
        head = head->next;
    }
}

// void freeList(ListNode* head){
//     ListNode *next_node = head->next;
//     head->next = nullptr;
//     // head->val  = NULL;
//     delete head;
//     if(next_node != nullptr){
//         freeList(next_node);
//     }
// }
/*
上面的是一种use after free的写法，freeList用递归已经把所有的全部节点全部删掉了，但是还是操作了head->next，删掉就行了
*/
void freeList(ListNode *head)
{
    ListNode *next_node = head->next;
    delete head;
    if (next_node)
    {
        freeList(next_node);
    }
}

int main()
{
    ListNode *node1 = new ListNode(1);
    ListNode *node2 = new ListNode(2);
    ListNode *node3 = new ListNode(3);
    node1->next = node2;
    node2->next = node3;
    printList(node1);
    freeList(node1);
    //printList(node1); 这个时候运行这一行会导致未定义行为
}