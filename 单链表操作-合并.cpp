#include <iostream>
using namespace std;

// 节点定义：单链表的基本单元
struct Node {
    int data;    // 存放整数数据
    Node* next;  // 指向下一个节点
    Node(int v = 0) : data(v), next(nullptr) {}
};

// 带头结点的单链表类
class SinglyLinkedList {
public:
    // 构造：创建头结点
    SinglyLinkedList() {
        head = new Node(); // 头结点（不存放用户数据）
    }

    // 析构：释放所有节点（防止内存泄漏）
    ~SinglyLinkedList() {
        clear();
        delete head;
    }

    // 在尾部追加一个值（用于输入构造）
    void append(int v) {
        Node* p = head;
        while (p->next) p = p->next; // 找到最后一个节点
        p->next = new Node(v);       // 在尾部插入新节点
    }

    // 打印链表（每个元素后带空格，行尾换行）
    void printWithTrailingSpace() const {
        Node* p = head->next; // 跳过头结点，从第一个实际节点开始
        while (p) {
            cout << p->data << " ";
            p = p->next;
        }
        cout << endl;
    }

    // 将另一个有序链表（other）合并到当前链表中（非递减），原地操作，不分配新节点
    // 合并后：this 持有合并后的链表，other 变为空表（head->next = nullptr）
    void mergeWith(SinglyLinkedList& other) {
        Node* p1 = this->head->next;      // 指向第一个链表的第一个实际节点
        Node* p2 = other.head->next;     // 指向第二个链表的第一个实际节点
        Node* tail = this->head;         // 合并链的尾指针，初始为 this 的头结点

        // 一次比较一个节点，选择较小的节点接到 tail 后面
        while (p1 && p2) {
            if (p1->data <= p2->data) {
                tail->next = p1;        // 把 p1 节点接到合并链尾
                p1 = p1->next;         // p1 前进一步
                tail = tail->next;     // tail 前进一步（现在指向刚接上的节点）
            } else {
                tail->next = p2;        // 把 p2 节点接到合并链尾
                p2 = p2->next;         // p2 前进一步
                tail = tail->next;     // tail 前进一步
            }
        }

        // 把剩余部分接上（要么 p1 非空，要么 p2 非空，要么都空）
        tail->next = (p1 ? p1 : p2);

        // 把 other 变为空表（它的节点已被链接到 this 中）
        other.head->next = nullptr;
    }

    // 清空链表（释放节点）
    void clear() {
        Node* p = head->next;
        while (p) {
            Node* t = p->next;
            delete p;
            p = t;
        }
        head->next = nullptr;
    }

private:
    Node* head; // 头结点
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0; // 读取第一个链表长度
    SinglyLinkedList L1;
    for (int i = 0; i < n; ++i) {
        int v; cin >> v;
        L1.append(v);
    }

    int m;
    cin >> m; // 读取第二个链表长度
    SinglyLinkedList L2;
    for (int i = 0; i < m; ++i) {
        int v; cin >> v;
        L2.append(v);
    }

    cout << "合并前链表1为:";
    L1.printWithTrailingSpace();
    cout << "合并前链表2为:";
    L2.printWithTrailingSpace();

    L1.mergeWith(L2); // 原地合并 L2 到 L1

    cout << "合并后的单链表为:";
    L1.printWithTrailingSpace();

    return 0;
}
