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

bool search(Node* root, int key) {
    if (root == nullptr) return false;
    if (root->key == key) return true;
    if (key < root->key) return search(root->left, key);
    return search(root->right, key);
}

int main() {
    Node* root = nullptr;
    int bookIDs[] = {45, 25, 65, 15, 35, 55, 75};
    for (int id : bookIDs) root = insert(root, id);

    int id;
    for (int i = 0; i < 2; i++) {
        cout << "Enter Book ID to search: ";
        cin >> id;
        if (search(root, id))
            cout << "Book ID " << id << " exists in the library.\n";
        else
            cout << "Book ID " << id << " does NOT exist in the library.\n";
    }
    return 0;
}
