#include <iostream>
using namespace std;

const int CAP = 5;  // small capacity so "full" is easy to demonstrate

// ---------- 1. Array stack ----------
class ArrayStack {
    int data[CAP];
    int size = 0;
public:
    bool push(int x) {
        if (size == CAP) return false;   // full
        data[size] = x;
        size++;
        return true;
    }
    bool pop(int& x) {
        if (size == 0) return false;     // empty
        size--;
        x = data[size];
        return true;
    }
};

// ---------- 2. Linked stack ----------
class LinkedStack {
    struct Node { int value; Node* next; };
    Node* top = nullptr;
public:
    ~LinkedStack() { int x; while (pop(x)) {} }
    bool push(int x) {
        Node* n = new Node{x, top};      // new node points to old top
        top = n;
        return true;
    }
    bool pop(int& x) {
        if (top == nullptr) return false;
        Node* old = top;
        x = old->value;
        top = old->next;
        delete old;
        return true;
    }
};

// ---------- 3. Array queue ----------
class ArrayQueue {
    int data[CAP];
    int size = 0;
public:
    bool enqueue(int x) {
        if (size == CAP) return false;
        data[size] = x;
        size++;
        return true;
    }
    bool dequeue(int& x) {
        if (size == 0) return false;
        x = data[0];
        for (int i = 1; i < size; i++)   // shift everything left: O(n)
            data[i - 1] = data[i];
        size--;
        return true;
    }
};

// ---------- 4. Linked queue ----------
class LinkedQueue {
    struct Node { int value; Node* next; };
    Node* front = nullptr;
    Node* rear = nullptr;
public:
    ~LinkedQueue() { int x; while (dequeue(x)) {} }
    bool enqueue(int x) {
        Node* n = new Node{x, nullptr};
        if (rear == nullptr) front = n;  // queue was empty
        else rear->next = n;
        rear = n;
        return true;
    }
    bool dequeue(int& x) {
        if (front == nullptr) return false;
        Node* old = front;
        x = old->value;
        front = old->next;
        if (front == nullptr) rear = nullptr;  // queue became empty
        delete old;
        return true;
    }
};

// ---------- 5. Array deque ----------
class ArrayDeque {
    int data[CAP];
    int size = 0;
public:
    bool pushBack(int x) {
        if (size == CAP) return false;
        data[size] = x;
        size++;
        return true;
    }
    bool pushFront(int x) {
        if (size == CAP) return false;
        for (int i = size; i > 0; i--)   // shift right: O(n)
            data[i] = data[i - 1];
        data[0] = x;
        size++;
        return true;
    }
    bool popBack(int& x) {
        if (size == 0) return false;
        size--;
        x = data[size];
        return true;
    }
    bool popFront(int& x) {
        if (size == 0) return false;
        x = data[0];
        for (int i = 1; i < size; i++)   // shift left: O(n)
            data[i - 1] = data[i];
        size--;
        return true;
    }
};

// ---------- 6. Linked deque (doubly linked) ----------
class LinkedDeque {
    struct Node { int value; Node* prev; Node* next; };
    Node* front = nullptr;
    Node* rear = nullptr;
public:
    ~LinkedDeque() { int x; while (popFront(x)) {} }
    bool pushFront(int x) {
        Node* n = new Node{x, nullptr, front};
        if (front == nullptr) rear = n; else front->prev = n;
        front = n;
        return true;
    }
    bool pushBack(int x) {
        Node* n = new Node{x, rear, nullptr};
        if (rear == nullptr) front = n; else rear->next = n;
        rear = n;
        return true;
    }
    bool popFront(int& x) {
        if (front == nullptr) return false;
        Node* old = front;
        x = old->value;
        front = old->next;
        if (front == nullptr) rear = nullptr; else front->prev = nullptr;
        delete old;
        return true;
    }
    bool popBack(int& x) {
        if (rear == nullptr) return false;
        Node* old = rear;
        x = old->value;
        rear = old->prev;
        if (rear == nullptr) front = nullptr; else rear->next = nullptr;
        delete old;
        return true;
    }
};

// ---------- printing helpers ----------
void showAdd(const char* name, bool ok, int v) {
    if (ok) cout << "  " << name << "(" << v << ")\n";
    else    cout << "  " << name << "(" << v << ") -> FULL, rejected\n";
}
void showRemove(const char* name, bool ok, const int& v) {
    if (ok) cout << "  " << name << "() -> " << v << "\n";
    else    cout << "  " << name << "() -> EMPTY, nothing removed\n";
}

int main() {
    int x = 0;

    cout << "=== Array stack ===\n";
    ArrayStack as;
    showRemove("pop", as.pop(x), x);                  // empty case
    showAdd("push", as.push(1), 1);
    showAdd("push", as.push(2), 2);
    showAdd("push", as.push(3), 3);
    showRemove("pop", as.pop(x), x);                  // 3
    showAdd("push", as.push(4), 4);
    showAdd("push", as.push(5), 5);
    showAdd("push", as.push(6), 6);                   // now full
    showAdd("push", as.push(7), 7);                   // rejected
    showRemove("pop", as.pop(x), x);                  // 6
    showRemove("pop", as.pop(x), x);                  // 5
    showRemove("pop", as.pop(x), x);                  // 4

    cout << "\n=== Linked stack ===\n";
    LinkedStack ls;
    showRemove("pop", ls.pop(x), x);
    showAdd("push", ls.push(1), 1);
    showAdd("push", ls.push(2), 2);
    showAdd("push", ls.push(3), 3);
    showRemove("pop", ls.pop(x), x);
    showAdd("push", ls.push(4), 4);
    showAdd("push", ls.push(5), 5);
    showAdd("push", ls.push(6), 6);
    showRemove("pop", ls.pop(x), x);
    showRemove("pop", ls.pop(x), x);
    showRemove("pop", ls.pop(x), x);
    showRemove("pop", ls.pop(x), x);

    cout << "\n=== Array queue ===\n";
    ArrayQueue aq;
    showRemove("dequeue", aq.dequeue(x), x);
    showAdd("enqueue", aq.enqueue(1), 1);
    showAdd("enqueue", aq.enqueue(2), 2);
    showAdd("enqueue", aq.enqueue(3), 3);
    showRemove("dequeue", aq.dequeue(x), x);          // 1
    showAdd("enqueue", aq.enqueue(4), 4);
    showAdd("enqueue", aq.enqueue(5), 5);
    showAdd("enqueue", aq.enqueue(6), 6);             // now full
    showAdd("enqueue", aq.enqueue(7), 7);             // rejected
    showRemove("dequeue", aq.dequeue(x), x);          // 2
    showRemove("dequeue", aq.dequeue(x), x);          // 3
    showRemove("dequeue", aq.dequeue(x), x);          // 4

    cout << "\n=== Linked queue ===\n";
    LinkedQueue lq;
    showRemove("dequeue", lq.dequeue(x), x);
    showAdd("enqueue", lq.enqueue(1), 1);
    showAdd("enqueue", lq.enqueue(2), 2);
    showAdd("enqueue", lq.enqueue(3), 3);
    showRemove("dequeue", lq.dequeue(x), x);
    showAdd("enqueue", lq.enqueue(4), 4);
    showAdd("enqueue", lq.enqueue(5), 5);
    showRemove("dequeue", lq.dequeue(x), x);
    showRemove("dequeue", lq.dequeue(x), x);
    showRemove("dequeue", lq.dequeue(x), x);
    showRemove("dequeue", lq.dequeue(x), x);
    showRemove("dequeue", lq.dequeue(x), x);          // empty again

    cout << "\n=== Array deque ===\n";
    ArrayDeque ad;
    showRemove("popFront", ad.popFront(x), x);
    showAdd("pushBack", ad.pushBack(1), 1);           // [1]
    showAdd("pushFront", ad.pushFront(2), 2);         // [2 1]
    showAdd("pushBack", ad.pushBack(3), 3);           // [2 1 3]
    showRemove("popBack", ad.popBack(x), x);          // 3
    showRemove("popFront", ad.popFront(x), x);        // 2
    showAdd("pushFront", ad.pushFront(4), 4);         // [4 1]
    showAdd("pushFront", ad.pushFront(5), 5);         // [5 4 1]
    showAdd("pushBack", ad.pushBack(6), 6);           // [5 4 1 6]
    showAdd("pushBack", ad.pushBack(7), 7);           // full
    showAdd("pushBack", ad.pushBack(8), 8);           // rejected
    showRemove("popFront", ad.popFront(x), x);        // 5
    showRemove("popBack", ad.popBack(x), x);          // 7

    cout << "\n=== Linked deque ===\n";
    LinkedDeque ld;
    showRemove("popFront", ld.popFront(x), x);
    showAdd("pushBack", ld.pushBack(1), 1);
    showAdd("pushFront", ld.pushFront(2), 2);
    showAdd("pushBack", ld.pushBack(3), 3);
    showRemove("popBack", ld.popBack(x), x);
    showRemove("popFront", ld.popFront(x), x);
    showAdd("pushFront", ld.pushFront(4), 4);
    showAdd("pushFront", ld.pushFront(5), 5);
    showAdd("pushBack", ld.pushBack(6), 6);
    showRemove("popFront", ld.popFront(x), x);
    showRemove("popBack", ld.popBack(x), x);
    showRemove("popBack", ld.popBack(x), x);
    showRemove("popBack", ld.popBack(x), x);
    showRemove("popBack", ld.popBack(x), x);          // empty again
    return 0;
}