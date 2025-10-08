#include <iostream>
using namespace std;

// 节点结构体：单链表的基本单元
struct Node {
    int data;    // 存放的数据
    Node* next;  // 指向下一个节点的指针
    Node(int v = 0) : data(v), next(nullptr) {}
};

// 带头结点的单链表类
class SinglyLinkedList {
public:
    // 构造函数：创建带头结点的空链表
    SinglyLinkedList() {
        head = new Node(); // 头结点
    }

    // 析构函数：释放所有节点占用的内存
    ~SinglyLinkedList() {
        clear();
        delete head;
    }

    // 在链表尾部追加一个值
    void append(int v) {
        Node* p = head;
        while (p->next) p = p->next; // 找到最后一个节点
        p->next = new Node(v);      // 在尾部插入新节点
    }

    // 打印链表（每个元素后面带一个空格，最后换行）
    void printWithTrailingSpace() const {
        Node* p = head->next; // 跳过头结点，从第一个实际节点开始
        while (p) {
            cout << p->data << " ";
            p = p->next;
        }
        cout << endl;
    }

    // 就地反转链表
    void reverse() {
        Node* prev = nullptr;        // 已反转部分的头（最开始为空）
        Node* curr = head->next;     // 当前正在处理的节点（从第一个实际节点开始）
        while (curr) {
            Node* nxt = curr->next;  // 暂存下一个节点（因为接下来会改变 curr->next）
            curr->next = prev;       // 把当前节点指向已反转部分（实现反转一小步）
            prev = curr;             // 扩大已反转部分（prev 前移）
            curr = nxt;              // 继续处理下一个节点
        }
        head->next = prev;           // 反转完成后，把头结点指向新的第一个节点
    }

    // 清空链表（释放每个节点）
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
    Node* head; // 头结点（不存放用户数据）
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0; // 读取元素个数，若无输入则退出
    SinglyLinkedList L;

    for (int i = 0; i < n; ++i) {
        int v;
        cin >> v;
        L.append(v);
    }

    cout << "倒置前为：";
    L.printWithTrailingSpace();

    L.reverse();

    cout << "倒置后为：";
    L.printWithTrailingSpace();

    return 0;
}
