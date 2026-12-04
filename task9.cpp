#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

class Node {
public:
    int key, height;
    Node *left, *right;
    Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

int height(Node* n) { return n ? n->height : 0; }
int getBalance(Node* n) { return n ? height(n->left) - height(n->right) : 0; }
void updateHeight(Node* n) { n->height = 1 + max(height(n->left), height(n->right)); }

Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;
    x->right = y; y->left = T2;
    updateHeight(y); updateHeight(x);
    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;
    y->left = x; x->right = T2;
    updateHeight(x); updateHeight(y);
    return y;
}

Node* insert(Node* node, int key) {
    if (!node) return new Node(key);
    if (key < node->key) node->left = insert(node->left, key);
    else if (key > node->key) node->right = insert(node->right, key);
    else return node;

    updateHeight(node);
    int b = getBalance(node);
    if (b > 1 && key < node->left->key) return rightRotate(node);
    if (b < -1 && key > node->right->key) return leftRotate(node);
    if (b > 1 && key > node->left->key) { node->left = leftRotate(node->left); return rightRotate(node); }
    if (b < -1 && key < node->right->key) { node->right = rightRotate(node->right); return leftRotate(node); }
    return node;
}

Node* minValueNode(Node* node) {
    while (node->left) node = node->left;
    return node;
}

Node* deleteNode(Node* root, int key) {
    if (!root) return root;
    if (key < root->key) root->left = deleteNode(root->left, key);
    else if (key > root->key) root->right = deleteNode(root->right, key);
    else {
        if (!root->left || !root->right) {
            Node* child = root->left ? root->left : root->right;
            delete root;
            return child;
        }
        Node* succ = minValueNode(root->right);
        root->key = succ->key;
        root->right = deleteNode(root->right, succ->key);
    }
    updateHeight(root);
    int b = getBalance(root);
    if (b > 1 && getBalance(root->left) >= 0) return rightRotate(root);
    if (b > 1 && getBalance(root->left) < 0) { root->left = leftRotate(root->left); return rightRotate(root); }
    if (b < -1 && getBalance(root->right) <= 0) return leftRotate(root);
    if (b < -1 && getBalance(root->right) > 0) { root->right = rightRotate(root->right); return leftRotate(root); }
    return root;
}

Node* search(Node* root, int key) {
    if (!root || root->key == key) return root;
    if (key < root->key) return search(root->left, key);
    return search(root->right, key);
}

void collectLeaves(Node* root, vector<int>& leaves) {
    if (!root) return;
    collectLeaves(root->left, leaves);
    if (!root->left && !root->right) leaves.push_back(root->key);
    collectLeaves(root->right, leaves);
}

vector<int> getLeavesAscending(Node* root) {
    vector<int> leaves;
    collectLeaves(root, leaves);
    return leaves;
}

void inorder(Node* root) {
    if (!root) return;
    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

int main() {
    Node* root = nullptr;
    for (int x : {40, 20, 60, 10, 30, 50, 70, 25, 35}) root = insert(root, x);

    for (int k : {25, 55, 70}) {
        Node* res = search(root, k);
        cout << "Search " << k << ": " << (res ? "Found" : "Not Found") << endl;
    }

    // Delete root node
    if (root) {
        cout << "Deleting root (" << root->key << ")\n";
        root = deleteNode(root, root->key);
    }

    // Insert 15, 5, 65, 75, 80
    for (int x : {15, 5, 65, 75, 80}) root = insert(root, x);

    // Delete all leaf nodes > 60 (collect first, then delete & rebalance each)
    vector<int> leaves = getLeavesAscending(root);
    cout << "Leaves before deletion: ";
    for (int l : leaves) cout << l << " ";
    cout << endl;

    for (int l : leaves) {
        if (l > 60) {
            cout << "Deleting leaf > 60: " << l << endl;
            root = deleteNode(root, l);
        }
    }

    cout << "Final Tree (Inorder): ";
    inorder(root);
    cout << "\nFinal Height: " << height(root) << endl;
    return 0;
}
