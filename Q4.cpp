#include <iostream>
using namespace std;

struct Node {
    int val;
    Node *next;
    Node() : val(0), next(nullptr) {}
    Node(int val) : val(val), next(nullptr) {}
    Node(int val, Node *next) : val(val), next(next) {}
};

class List {
private:
    Node *head;
    int lengthHelper(Node* cur, int count) {
        if (cur == nullptr) {
            return count;
        }
        return lengthHelper(cur->next, count + 1);
    }
    bool searchHelper(Node* cur, int key) {
        if (cur == nullptr)
            return false;
        bool foundInRest = searchHelper(cur->next, key);

        if (cur->val == key)
            return true;

        return foundInRest;
    }

public:
    List() : head(nullptr) {}

    void append_right(int x) {
        if (!head) {
            head = new Node(x);
            return;
        }
        Node *cur = head;
        while (cur->next != nullptr) {
            cur = cur->next;
        }
        cur->next = new Node(x);
    }

    void append_left(int x) {
        Node *cur = new Node(x);
        cur->next = head;
        head = cur;
    }

    void remove(int x) {
        Node *cur = head, *prev = nullptr;
        if (head != nullptr && head->val == x) {
            prev = head;
            head = head->next;
            delete prev;
            return;
        }
        while (cur != nullptr && cur->val != x) {
            prev = cur;
            cur = cur->next;
        }
        if (cur != nullptr) {
            prev->next = cur->next;
            delete cur;
        }
    }

    void insert_at_index(int pos, int val) {
        int idx = 0;
        Node *cur = head, *prev = nullptr;
        if (pos == 0) {
            append_left(val);
            return;
        }
        while (cur != nullptr && idx != pos) {
            prev = cur;
            cur = cur->next;
            idx++;
        }
        if (idx == pos) {
            if (cur == nullptr) {
                append_right(val);
            } else {
                Node *temp = new Node(val);
                prev->next = temp;
                temp->next = cur;
            }
        }
    }

    void print() {
        Node *cur = head;
        cout << "\nLinked List\n";
        while (cur != nullptr) {
            cout << cur->val << ((cur->next != nullptr) ? " -> " : "");
            cur = cur->next;
        }
        cout << endl;
    }

    int length() {
        return lengthHelper(head, 0);
    }
    bool search(int key) {
        return searchHelper(head, key);
    }
};

int main() {
    List lst;
    lst.append_right(10);
    lst.append_right(20);
    lst.append_right(30);
    lst.append_right(40);

    lst.print();

    int key;
    cout << "\nEnter value to search: ";
    cin >> key;

    if (lst.search(key))
        cout << key << " Found in the list.\n";
    else
        cout << key << " Not found in the list.\n";

    return 0;
}
