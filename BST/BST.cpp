#include <iostream>
#include <stack>
#include <queue>
#include <vector>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

void insert(Node* root, int value) {
    Node* current = root;

    while (current) {
        if (value == current->data) return;

        if (value < current->data) {
            if (!current->left) {
                current->left = new Node(value);
                return;
            }
            current = current->left;
        }
        else {
            if (!current->right) {
                current->right = new Node(value);
                return;
            }
            current = current->right;
        }
    }
}

Node* insertRecursive(Node* root, int value) {
    if (!root)
        return new Node(value);

    if (value < root->data)
        root->left = insertRecursive(root->left, value);

    else if (value > root->data)
        root->right = insertRecursive(root->right, value);

    return root;
}

void levelOrder(Node* root) {
    if (!root) return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* current = q.front();
        q.pop();

        cout << current->data << " ";

        if (current->left)
            q.push(current->left);

        if (current->right)
            q.push(current->right);
    }
}

void preorder(Node* root) {
    if (!root) return;

    stack<Node*> s;
    s.push(root);

    while (!s.empty()) {
        Node* current = s.top();
        s.pop();

        cout << current->data << " ";

        if (current->right)
            s.push(current->right);

        if (current->left)
            s.push(current->left);
    }
}

void preorderRecursive(Node* root) {
    if (!root) return;

    cout << root->data << " ";
    preorderRecursive(root->left);
    preorderRecursive(root->right);
}

void inorder(Node* root) {
    stack<Node*> s;
    Node* current = root;

    while (current || !s.empty()) {
        while (current) {
            s.push(current);
            current = current->left;
        }

        current = s.top();
        s.pop();

        cout << current->data << " ";

        current = current->right;
    }
}

void inorderRecursive(Node* root) {
    if (!root) return;

    inorderRecursive(root->left);
    cout << root->data << " ";
    inorderRecursive(root->right);
}

void postorder(Node* root) {
    if (!root) return;

    stack<Node*> s1, s2;
    s1.push(root);

    while (!s1.empty()) {
        Node* current = s1.top();
        s1.pop();

        s2.push(current);

        if (current->left)
            s1.push(current->left);

        if (current->right)
            s1.push(current->right);
    }

    while (!s2.empty()) {
        cout << s2.top()->data << " ";
        s2.pop();
    }
}

void postorderRecursive(Node* root) {
    if (!root) return;

    postorderRecursive(root->left);
    postorderRecursive(root->right);
    cout << root->data << " ";
}

void reverseInorder(Node* root) {
    stack<Node*> s;
    Node* current = root;

    while (current || !s.empty()) {
        while (current) {
            s.push(current);
            current = current->right;
        }

        current = s.top();
        s.pop();

        cout << current->data << " ";

        current = current->left;
    }
}

void reverseInorderRecursive(Node* root) {
    if (!root) return;

    reverseInorderRecursive(root->right);
    cout << root->data << " ";
    reverseInorderRecursive(root->left);
}

void deleteTree(Node* root) {
    if (!root) return;

    stack<Node*> s;
    s.push(root);

    while (!s.empty()) {
        Node* current = s.top();
        s.pop();

        if (current->left)
            s.push(current->left);

        if (current->right)
            s.push(current->right);

        current->left = nullptr;
        current->right = nullptr;

        delete current;
    }
}

void deleteTreeRecursive(Node* root) {
    if (!root) return;

    deleteTreeRecursive(root->left);
    deleteTreeRecursive(root->right);

    delete root;
}

int findMin(Node* root) {
    if (!root) return -1;

    while (root->left)
        root = root->left;

    return root->data;
}

int findMax(Node* root) {
    if (!root) return -1;

    while (root->right)
        root = root->right;

    return root->data;
}

int countNodes(Node* root) {
    if (!root) return 0;

    stack<Node*> s;
    s.push(root);

    int count = 0;

    while (!s.empty()) {
        Node* current = s.top();
        s.pop();

        count++;

        if (current->left)
            s.push(current->left);

        if (current->right)
            s.push(current->right);
    }

    return count;
}

int sumNodes(Node* root) {
    if (!root) return 0;

    stack<Node*> s;
    s.push(root);

    int sum = 0;

    while (!s.empty()) {
        Node* current = s.top();
        s.pop();

        sum += current->data;

        if (current->left)
            s.push(current->left);

        if (current->right)
            s.push(current->right);
    }

    return sum;
}

double average(Node* root) {
    int count = countNodes(root);

    if (count == 0) return 0;

    return (double)sumNodes(root) / count;
}

int maxIndex(Node* root) {
    if (!root) return 0;

    stack<pair<Node*, int>> s;
    s.push({root, 1});

    int maximum = 1;

    while (!s.empty()) {
        Node* current = s.top().first;
        int index = s.top().second;
        s.pop();

        maximum = max(maximum, index);

        if (current->left)
            s.push({current->left, index * 2});

        if (current->right)
            s.push({current->right, index * 2 + 1});
    }

    return maximum;
}

vector<int> treeToArray(Node* root) {
    if (!root) return {};

    vector<int> arr(maxIndex(root) + 1, -1);

    stack<pair<Node*, int>> s;
    s.push({root, 1});

    while (!s.empty()) {
        Node* current = s.top().first;
        int index = s.top().second;
        s.pop();

        arr[index] = current->data;

        if (current->left)
            s.push({current->left, index * 2});

        if (current->right)
            s.push({current->right, index * 2 + 1});
    }

    return arr;
}

int main() {
        vector<int> values = {15, 9, 22, 5, 12, 18, 27, 3, 7};

        Node* root = new Node(values[0]);

        for (int i = 1; i < values.size(); i++) {
            insert(root, values[i]);
        }

        cout << "ITERATIVE FUNCTIONS" << endl;

        cout << "Level order: ";
        levelOrder(root);
        cout << endl;

        cout << "Preorder: ";
        preorder(root);
        cout << endl;

        cout << "Inorder: ";
        inorder(root);
        cout << endl;

        cout << "Postorder: ";
        postorder(root);
        cout << endl;

        cout << "Reverse inorder: ";
        reverseInorder(root);
        cout << endl;

        cout << "Min: " << findMin(root) << endl;
        cout << "Max: " << findMax(root) << endl;
        cout << "Number of nodes: " << countNodes(root) << endl;
        cout << "Sum: " << sumNodes(root) << endl;
        cout << "Average: " << average(root) << endl;
        cout << "Max index: " << maxIndex(root) << endl;

        vector<int> treeArray = treeToArray(root);

        cout << "Array representation: ";
        for (int i = 1; i < treeArray.size(); i++) {
            cout << treeArray[i] << " ";
        }
        cout << endl;

        cout << "\nRECURSIVE FUNCTIONS" << endl;

        cout << "Preorder: ";
        preorderRecursive(root);
        cout << endl;

        cout << "Inorder: ";
        inorderRecursive(root);
        cout << endl;

        cout << "Postorder: ";
        postorderRecursive(root);
        cout << endl;

        cout << "Reverse inorder: ";
        reverseInorderRecursive(root);
        cout << endl;

        Node* secondTree = nullptr;

        for (int i = 0; i < values.size(); i++) {
            secondTree = insertRecursive(secondTree, values[i]);
        }

        cout << "Tree created with recursive insertion: ";
        levelOrder(secondTree);
        cout << endl;

        deleteTree(root);
        root = nullptr;

        deleteTreeRecursive(secondTree);
        secondTree = nullptr;

        return 0;
    }