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
    if (key < root->key) root->left = insert(root->left, key);
    else if (key > root->key) root->right = insert(root->right, key);
    return root;
}

Node* minValueNode(Node* node) {
    while (node && node->left != nullptr)
        node = node->left;
    return node;
}

Node* deleteNode(Node* root, int key) {
    if (root == nullptr) return nullptr;
    if (key < root->key) {
        root->left = deleteNode(root->left, key);
    } else if (key > root->key) {
        root->right = deleteNode(root->right, key);
    } else {
        if (root->left == nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
        Node* succ = minValueNode(root->right);
        root->key = succ->key;
        root->right = deleteNode(root->right, succ->key);
    }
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
    int employees[] = {50, 30, 70, 20, 40, 60, 80};
    for (int e : employees) root = insert(root, e);

    cout << "Before deletion (Inorder): ";
    inorder(root);
    cout << endl;

    int delID;
    cout << "Enter Employee ID with two children to delete (e.g., 50, 30, 70): ";
    cin >> delID;
    root = deleteNode(root, delID);

    cout << "After deletion (Inorder): ";
    inorder(root);
    cout << endl;
    return 0;
}
