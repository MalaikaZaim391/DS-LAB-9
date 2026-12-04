#include <iostream>
#include <algorithm>
using namespace std;

int totalRotations = 0; 

class AVLNode {
public:
    int key, height;
    AVLNode *left, *right;
    AVLNode(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

int height(AVLNode* n) { return n ? n->height : 0; }
int getBalance(AVLNode* n) { return n ? height(n->left) - height(n->right) : 0; }
void updateHeight(AVLNode* n) { n->height = 1 + max(height(n->left), height(n->right)); }

AVLNode* rightRotate(AVLNode* y) {
    totalRotations++;
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

AVLNode* leftRotate(AVLNode* x) {
    totalRotations++;
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

AVLNode* insert(AVLNode* node, int key) {
    if (!node) return new AVLNode(key);
    if (key < node->key) node->left = insert(node->left, key);
    else if (key > node->key) node->right = insert(node->right, key);
    else return node;

    updateHeight(node);
    int b = getBalance(node);

    if (b > 1 && key < node->left->key) return rightRotate(node);
    if (b < -1 && key > node->right->key) return leftRotate(node);
    if (b > 1 && key > node->left->key) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (b < -1 && key < node->right->key) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

AVLNode* minValueNode(AVLNode* node) {
    while (node->left) node = node->left;
    return node;
}

AVLNode* deleteNode(AVLNode* root, int key) {
    if (!root) return root;
    if (key < root->key) root->left = deleteNode(root->left, key);
    else if (key > root->key) root->right = deleteNode(root->right, key);
    else {
        if (!root->left || !root->right) {
            AVLNode* child = root->left ? root->left : root->right;
            delete root;
            return child;
        }
        AVLNode* succ = minValueNode(root->right);
        root->key = succ->key;
        root->right = deleteNode(root->right, succ->key);
    }

    updateHeight(root);
    int b = getBalance(root);

    if (b > 1 && getBalance(root->left) >= 0) return rightRotate(root);
    if (b > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (b < -1 && getBalance(root->right) <= 0) return leftRotate(root);
    if (b < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

void printBalanceFactors(AVLNode* root) {
    if (!root) return;
    printBalanceFactors(root->left);
    cout << root->key << "(BF:" << getBalance(root) << ") ";
    printBalanceFactors(root->right);
}

void displayStatus(AVLNode* root, const string& op) {
    cout << "=== After " << op << " ===\n";
    cout << "Root: " << (root ? to_string(root->key) : "NULL")
         << " | Height: " << height(root)
         << " | Total Rotations: " << totalRotations << "\nBFs: ";
    printBalanceFactors(root);
    cout << "\n\n";
}

int main() {
    AVLNode* root = nullptr;
    int initial[] = {50, 30, 70, 20, 40, 60, 80, 10, 25, 35, 45};
    for (int x : initial) root = insert(root, x);
    displayStatus(root, "Initial Inserts");

    for (int x : {5, 15, 22, 27}) {
        root = insert(root, x);
        displayStatus(root, "Insert " + to_string(x));
    }

    root = deleteNode(root, 80);
    displayStatus(root, "Delete 80");

    for (int x : {90, 100}) {
        root = insert(root, x);
        displayStatus(root, "Insert " + to_string(x));
    }

    for (int x : {70, 60}) {
        root = deleteNode(root, x);
        displayStatus(root, "Delete " + to_string(x));
    }
    return 0;
}
