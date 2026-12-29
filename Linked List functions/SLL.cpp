#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

class SLL {
public:
    Node* head = nullptr;

    ~SLL() {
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

        if (!head) {
            head = newNode;
            return;
        }

        Node* temp = head;

        while (temp->next)
            temp = temp->next;

        temp->next = newNode;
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

        while (temp->next->next)
            temp = temp->next;

        delete temp->next;
        temp->next = nullptr;
    }

    void RemoveValue(int value) {
        if (!head) return;

        if (head->data == value) {
            Node* del = head;
            head = head->next;
            delete del;
            return;
        }

        Node* temp = head;

        while (temp->next && temp->next->data != value)
            temp = temp->next;

        if (temp->next) {
            Node* del = temp->next;
            temp->next = del->next;
            delete del;
        }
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
    SLL list;

    list.AddNode(1);
    list.AddNode(2);
    list.AddNode(3);
    list.AddNode(4);
    list.AddNode(5);

    list.Print();

    cout << "\nFinding value 30: ";
    cout << (list.FindValue(30) ? "Found" : "Not found") << endl;

    cout << "Index of 30: " << list.FindIndex(30) << endl;

    cout << "\nRemoving last node:" << endl;
    list.RemoveNode();
    list.Print();

    cout << "\nRemoving value 20:" << endl;
    list.RemoveValue(20);
    list.Print();

    cout << "\nFinding value 20: ";
    cout << (list.FindValue(20) ? "Found" : "Not found") << endl;

    cout << "Index of 20: " << list.FindIndex(20) << endl;

    return 0;
}
