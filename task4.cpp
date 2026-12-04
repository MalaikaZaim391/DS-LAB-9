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

Node* deleteOneChild(Node* root, int key) {
    if (root == nullptr) return nullptr;
    if (key < root->key) {
        root->left = deleteOneChild(root->left, key);
    } else if (key > root->key) {
        root->right = deleteOneChild(root->right, key);
    } else {
        if (root->left == nullptr && root->right != nullptr) {
            Node* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr && root->left != nullptr) {
            Node* temp = root->left;
            delete root;
            return temp;
        }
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
    int patients[] = {50, 30, 70, 20, 40, 60};
    for (int p : patients) root = insert(root, p);

    cout << "Before deletion (Inorder): ";
    inorder(root);
    cout << endl;

    int delID;
    cout << "Enter Patient ID with one child to delete (70): ";
    cin >> delID;
    root = deleteOneChild(root, delID);

    cout << "After deletion (Inorder): ";
    inorder(root);
    cout << endl;
    return 0;
}
