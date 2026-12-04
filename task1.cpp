#include <iostream>
using namespace std;

class Node {
public:
    int key;
    Node* left;
    Node* right;
    Node(int val) : key(val), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int key) {
    if (root == nullptr) return new Node(key);
    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    return root;
}

void inorder(Node* root) {
    if (root == nullptr) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

int main() {
    Node* root = nullptr;
    int initialRolls[] = {50, 30, 70, 20, 40, 60, 80};
    for (int r : initialRolls) root = insert(root, r);

    int newRoll;
    cout << "Enter new student roll number to insert: ";
    cin >> newRoll;
    root = insert(root, newRoll);

    cout << "Updated BST (Inorder Traversal): ";
    inorder(root);
    cout << endl;
    return 0;
}
