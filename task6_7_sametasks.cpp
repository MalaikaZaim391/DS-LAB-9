#include <iostream>
#include <algorithm>
#include <queue>
using namespace std;

class AVLNode {
public:
    int key;
    int height;
    AVLNode* left;
    AVLNode* right;
    AVLNode(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

int height(AVLNode* n) { return n ? n->height : 0; }
int getBalance(AVLNode* n) { return n ? height(n->left) - height(n->right) : 0; }
void updateHeight(AVLNode* n) { n->height = 1 + max(height(n->left), height(n->right)); }

AVLNode* rightRotate(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    x->right = y;
    y->left = T2;
    updateHeight(y);
    updateHeight(x);
    return x;
}

AVLNode* leftRotate(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

AVLNode* insert(AVLNode* node, int key) {
    if (node == nullptr) return new AVLNode(key);

    if (key < node->key) node->left = insert(node->left, key);
    else if (key > node->key) node->right = insert(node->right, key);
    else return node;

    updateHeight(node);
    int balance = getBalance(node);
    cout << "  Affected node " << node->key << " -> BF = " << balance << endl;

    if (balance > 1 && key < node->left->key) {
        cout << "  [LL Rotation at " << node->key << "]\n";
        return rightRotate(node);
    }
    if (balance < -1 && key > node->right->key) {
        cout << "  [RR Rotation at " << node->key << "]\n";
        return leftRotate(node);
    }
    if (balance > 1 && key > node->left->key) {
        cout << "  [LR Rotation at " << node->key << "]\n";
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }
    if (balance < -1 && key < node->right->key) {
        cout << "  [RL Rotation at " << node->key << "]\n";
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }
    return node;
}

AVLNode* minValueNode(AVLNode* node) {
    while (node->left != nullptr) node = node->left;
    return node;
}

AVLNode* deleteNode(AVLNode* root, int key) {
    if (root == nullptr) return root;

    if (key < root->key) root->left = deleteNode(root->left, key);
    else if (key > root->key) root->right = deleteNode(root->right, key);
    else {
        if (root->left == nullptr || root->right == nullptr) {
            AVLNode* child = root->left ? root->left : root->right;
            delete root;
            return child;
        }
        AVLNode* succ = minValueNode(root->right);
        root->key = succ->key;
        root->right = deleteNode(root->right, succ->key);
    }

    updateHeight(root);
    int balance = getBalance(root);
    cout << "  Post-delete node " << root->key << " -> BF = " << balance << endl;

    if (balance > 1 && getBalance(root->left) >= 0) {
        cout << "  [LL Rotation at " << root->key << "]\n";
        return rightRotate(root);
    }
    if (balance > 1 && getBalance(root->left) < 0) {
        cout << "  [LR Rotation at " << root->key << "]\n";
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }
    if (balance < -1 && getBalance(root->right) <= 0) {
        cout << "  [RR Rotation at " << root->key << "]\n";
        return leftRotate(root);
    }
    if (balance < -1 && getBalance(root->right) > 0) {
        cout << "  [RL Rotation at " << root->key << "]\n";
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }
    return root;
}

void inorder(AVLNode* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

void levelOrder(AVLNode* root) {
    if (!root) return;
    queue<AVLNode*> q;
    q.push(root);
    while (!q.empty()) {
        AVLNode* curr = q.front(); q.pop();
        cout << curr->key << " ";
        if (curr->left) q.push(curr->left);
        if (curr->right) q.push(curr->right);
    }
}

int main() {
    AVLNode* root = nullptr;
    int inserts[] = {45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 5};
    for (int id : inserts) {
        cout << "Inserting " << id << ":\n";
        root = insert(root, id);
    }

    int deletes[] = {75, 65, 55};
    for (int id : deletes) {
        cout << "\nDeleting " << id << ":\n";
        root = deleteNode(root, id);
    }

    cout << "\nFinal Inorder Traversal: ";
    inorder(root);
    cout << "\nFinal Level-Order Traversal: ";
    levelOrder(root);
    cout << endl;
    return 0;
}
