#include <iostream>
using namespace std;

template <class T>
class ArrayList {
public:
    ArrayList(int size) {
        maxSize = size;
        arrayList = new T[maxSize];
        curLen = 0;
    }
    ~ArrayList() { delete[] arrayList; }

    bool Append(const T value) {
        if (curLen >= maxSize) return false;
        arrayList[curLen++] = value;
        return true;
    }

    // 在位置 p 插入（允许 p==curLen 在末尾插入）
    bool Insert(int p, const T value) {
        if (curLen >= maxSize) {
            return false;
        }
        if (p < 0 || p > curLen) {
            return false;
        }
        for (int i = curLen; i > p; --i) arrayList[i] = arrayList[i - 1];
        arrayList[p] = value;
        curLen++;
        return true;
    }

    // 删除位置 p
    bool DeleteAt(int p) {
        if (curLen == 0) {
            return false;
        }
        if (p < 0 || p >= curLen) {
            return false;
        }
        for (int i = p; i < curLen - 1; ++i) arrayList[i] = arrayList[i + 1];
        curLen--;
        return true;
    }

    // 返回第一个值为 x 的位置或 -1
    int GetPos(const T x) {
        for (int i = 0; i < curLen; ++i) if (arrayList[i] == x) return i;
        return -1;
    }

    int Length() const { return curLen; }

    void PrintArrayWithTrailingSpace() const {
        for (int i = 0; i < curLen; ++i) {
            cout << arrayList[i] << " ";
        }
        cout << endl;
    }

    void PrintArrayNoTrailingSpace() const {
        for (int i = 0; i < curLen; ++i) {
            if (i) cout << " ";
            cout << arrayList[i];
        }
        cout << endl;
    }

    T DeleteMinFillByLast() {
        if (curLen == 0) throw runtime_error("Empty list");
        int minIdx = 0;
        for (int i = 1; i < curLen; ++i) {
            if (arrayList[i] < arrayList[minIdx]) minIdx = i;
        }
        T minVal = arrayList[minIdx];
        // 用最后一个元素填补 minIdx 的位置（如果 minIdx 是最后一个则就是直接减长）
        arrayList[minIdx] = arrayList[curLen - 1];
        curLen--;
        return minVal;
    }

    // ii) 删除所有等于 x 的元素（保持其余元素的相对顺序）
    void DeleteAll(const T x) {
        int j = 0;
        for (int i = 0; i < curLen; ++i) {
            if (arrayList[i] != x) {
                arrayList[j++] = arrayList[i];
            }
        }
        curLen = j;
    }

    // iii) 删除值在 (s, t) 之间的所有元素，即 s < value < t（保持顺序）
    void DeleteRange(const T s, const T t) {
        if (!(s < t)) return; // 若 s >= t，不删除任何元素（可按需改）
        int j = 0;
        for (int i = 0; i < curLen; ++i) {
            if (!(arrayList[i] > s && arrayList[i] < t)) { // 保留不在 (s,t) 的元素
                arrayList[j++] = arrayList[i];
            }
        }
        curLen = j;
    }

private:
    T* arrayList;
    int maxSize;
    int curLen;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    ArrayList<int> arr(n);

    for (int i = 0; i < n; ++i) {
        int v; cin >> v;
        arr.Append(v);
    }
    int x; cin >> x;
    int s, t; cin >> s >> t;

    // 输出初始
    cout << "顺序表数据为:";
    arr.PrintArrayWithTrailingSpace();

    // 删除第一个最小值并用最后一个元素填补
    int minVal = arr.DeleteMinFillByLast();
    cout << "删除最小值后为:";
    arr.PrintArrayWithTrailingSpace();
    cout << "最小值:" << minVal << "\n";

    // 删除所有等于 x 的元素
    arr.DeleteAll(x);
    cout << "删除相同值后为:";
    arr.PrintArrayWithTrailingSpace();

    // 删除值在 (s, t) 之间的所有元素
    arr.DeleteRange(s, t);
    cout << "删除指定范围数值后为:";
    // 按示例最后一行格式（示例最后一行没有额外末尾空格），先用无尾空格的打印
    arr.PrintArrayNoTrailingSpace();

    return 0;
}
