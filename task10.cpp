#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;

class Node {
public:
    int key;
    Node *left, *right;
    Node(int k) : key(k), left(nullptr), right(nullptr) {}
};

Node* bstInsert(Node* root, int key) {
    if (!root) return new Node(key);
    if (key < root->key) root->left = bstInsert(root->left, key);
    else if (key > root->key) root->right = bstInsert(root->right, key);
    return root;
}

int height(Node* root) {
    if (!root) return 0;
    return 1 + max(height(root->left), height(root->right));
}

int getBalance(Node* root) {
    if (!root) return 0;
    return height(root->left) - height(root->right);
}

void printBalanceFactors(Node* root) {
    if (!root) return;
    printBalanceFactors(root->left);
    cout << root->key << "(BF:" << getBalance(root) << ") ";
    printBalanceFactors(root->right);
}

int treeToVine(Node* dummy) {
    int count = 0;
    Node* tail = dummy;
    Node* rest = tail->right;
    while (rest != nullptr) {
        if (rest->left == nullptr) {
            tail = rest;
            rest = rest->right;
            count++;
        } else {
            Node* temp = rest->left;
            rest->left = temp->right;
            temp->right = rest;
            rest = temp;
            tail->right = temp;
        }
    }
    return count;
}

void compress(Node* dummy, int count) {
    Node* scanner = dummy;
    for (int i = 0; i < count; i++) {
        Node* child = scanner->right;
        Node* grandChild = child->right;
        scanner->right = grandChild;
        child->right = grandChild->left;
        grandChild->left = child;
        scanner = grandChild;
    }
}

Node* convertToAVL(Node* root) {
    if (!root) return nullptr;
    Node dummy(0);
    dummy.right = root;

    int n = treeToVine(&dummy);
    int m = (1 << (int)log2(n + 1)) - 1; 

    compress(&dummy, n - m);
    while (m > 1) {
        m /= 2;
        compress(&dummy, m);
    }
    return dummy.right;
}

bool verifyAVL(Node* root) {
    if (!root) return true;
    int bf = getBalance(root);
    if (bf < -1 || bf > 1) return false;
    return verifyAVL(root->left) && verifyAVL(root->right);
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

int main() {
    Node* root = nullptr;
    int vals[] = {100, 90, 80, 70, 60, 50, 40, 30, 20, 10};
    for (int v : vals) root = bstInsert(root, v);

    cout << "Initial BST Height: " << height(root) << endl;
    cout << "Initial Balance Factors: ";
    printBalanceFactors(root);
    cout << "\n\nConverting to AVL in-place using rotations...\n";

    root = convertToAVL(root);

    cout << "\nFinal AVL Tree Height: " << height(root) << endl;
    cout << "Final Inorder Traversal (Sorted): ";
    inorder(root);
    cout << "\nFinal Balance Factors: ";
    printBalanceFactors(root);
    cout << "\nValid AVL Tree? " << (verifyAVL(root) ? "Yes" : "No") << endl;
    return 0;
}
