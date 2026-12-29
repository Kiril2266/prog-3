#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

class CLL {
public:
    Node* head = nullptr;

    ~CLL() {
        if (!head) return;

        Node* current = head->next;

        while (current != head) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }

        delete head;
        head = nullptr;
    }

    void AddNode(int value) {
        Node* newNode = new Node;
        newNode->data = value;

        if (!head) {
            head = newNode;
            newNode->next = head;
            return;
        }

        Node* temp = head;

        while (temp->next != head)
            temp = temp->next;

        temp->next = newNode;
        newNode->next = head;
    }

    void Print() {
        if (!head) {
            cout << endl;
            return;
        }

        Node* temp = head;

        do {
            cout << temp->data << " ";
            temp = temp->next;
        } while (temp != head);

        cout << endl;
    }

    void RemoveNode() {
        if (!head) return;

        if (head->next == head) {
            delete head;
            head = nullptr;
            return;
        }

        Node* temp = head;

        while (temp->next->next != head)
            temp = temp->next;

        Node* del = temp->next;
        temp->next = head;

        delete del;
    }

    void RemoveValue(int value) {
        if (!head) return;

        if (head->data == value) {
            if (head->next == head) {
                delete head;
                head = nullptr;
                return;
            }

            Node* tail = head;

            while (tail->next != head)
                tail = tail->next;

            Node* del = head;
            head = head->next;
            tail->next = head;

            delete del;
            return;
        }

        Node* temp = head;

        while (temp->next != head && temp->next->data != value)
            temp = temp->next;

        if (temp->next != head) {
            Node* del = temp->next;
            temp->next = del->next;
            delete del;
        }
    }

    bool FindValue(int value) {
        if (!head) return false;

        Node* temp = head;

        do {
            if (temp->data == value)
                return true;

            temp = temp->next;
        } while (temp != head);

        return false;
    }

    int FindIndex(int value) {
        if (!head) return -1;

        Node* temp = head;
        int index = 0;

        do {
            if (temp->data == value)
                return index;

            temp = temp->next;
            index++;

        } while (temp != head);

        return -1;
    }
};

int main() {
    CLL list;

    list.AddNode(1);
    list.AddNode(2);
    list.AddNode(3);
    list.AddNode(4);
    list.AddNode(5);

    list.Print();

    cout << "\nFinding value 3: ";
    cout << (list.FindValue(3) ? "Found" : "Not found") << endl;

    cout << "Index of 3: " << list.FindIndex(3) << endl;

    cout << "\nRemoving last node:" << endl;
    list.RemoveNode();
    list.Print();

    cout << "\nRemoving value 2:" << endl;
    list.RemoveValue(2);
    list.Print();

    cout << "\nFinding value 2: ";
    cout << (list.FindValue(2) ? "Found" : "Not found") << endl;

    cout << "Index of 2: " << list.FindIndex(2) << endl;

    return 0;
}
