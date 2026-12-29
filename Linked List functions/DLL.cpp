#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;
};

class DLL {
public:
    Node* head = nullptr;

    ~DLL() {
        while (head) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    void AddNode(int value) {
        Node* newNode = new Node;
        newNode->data = value;
        newNode->next = nullptr;
        newNode->prev = nullptr;

        if (!head) {
            head = newNode;
            return;
        }

        Node* temp = head;

        while (temp->next)
            temp = temp->next;

        temp->next = newNode;
        newNode->prev = temp;
    }

    void Print() {
        Node* temp = head;

        while (temp) {
            cout << temp->data << " ";
            temp = temp->next;
        }

        cout << endl;
    }

    void RemoveNode() {
        if (!head) return;

        if (!head->next) {
            delete head;
            head = nullptr;
            return;
        }

        Node* temp = head;

        while (temp->next)
            temp = temp->next;

        temp->prev->next = nullptr;
        delete temp;
    }

    void RemoveValue(int value) {
        if (!head) return;

        Node* temp = head;

        while (temp && temp->data != value)
            temp = temp->next;

        if (!temp) return;

        if (temp == head) {
            head = head->next;

            if (head)
                head->prev = nullptr;

            delete temp;
            return;
        }

        temp->prev->next = temp->next;

        if (temp->next)
            temp->next->prev = temp->prev;

        delete temp;
    }

    bool FindValue(int value) {
        Node* temp = head;

        while (temp) {
            if (temp->data == value)
                return true;

            temp = temp->next;
        }

        return false;
    }

    int FindIndex(int value) {
        Node* temp = head;
        int index = 0;

        while (temp) {
            if (temp->data == value)
                return index;

            temp = temp->next;
            index++;
        }

        return -1;
    }
};

int main() {
    DLL list;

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
