#include <iostream>
#include <algorithm>
using namespace std;

class Node {
public:
    int key;
    int height;
    Node* left;
    Node* right;

    Node(int value) {
        key = value;
        height = 1;
        left = nullptr;
        right = nullptr;
    }
};

class AVLTree {
private:

    // Get the height of a node
    int getHeight(Node* node) {
        if (node == nullptr)
            return 0;

        return node->height;
    }

    // Calculate balance factor
    int getBalance(Node* node) {
        if (node == nullptr)
            return 0;

        return getHeight(node->left) -
               getHeight(node->right);
    }

    // Right rotation (LL case)
    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        // Update heights
        y->height = 1 + max(getHeight(y->left),
                            getHeight(y->right));

        x->height = 1 + max(getHeight(x->left),
                            getHeight(x->right));

        return x;
    }

    // Left rotation (RR case)
    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        // Update heights
        x->height = 1 + max(getHeight(x->left),
                            getHeight(x->right));

        y->height = 1 + max(getHeight(y->left),
                            getHeight(y->right));

        return y;
    }

    // Recursive insertion
    Node* insert(Node* node, int key) {

        // 1. Normal BST insertion
        if (node == nullptr)
            return new Node(key);

        if (key < node->key)
            node->left = insert(node->left, key);

        else if (key > node->key)
            node->right = insert(node->right, key);

        else
            return node; // No duplicates

        // 2. Update height
        node->height = 1 + max(getHeight(node->left),
                               getHeight(node->right));

        // 3. Calculate balance factor
        int balance = getBalance(node);

        // 4. Check and correct imbalance

        // LL Case
        if (balance > 1 && key < node->left->key)
            return rightRotate(node);

        // RR Case
        if (balance < -1 && key > node->right->key)
            return leftRotate(node);

        // LR Case
        if (balance > 1 && key > node->left->key) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && key < node->right->key) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    // Inorder traversal
    void inorder(Node* root) {
        if (root == nullptr)
            return;

        inorder(root->left);
        cout << root->key << " ";
        inorder(root->right);
    }

public:

    Node* root = nullptr;

    void insert(int key) {
        root = insert(root, key);
    }

    void display() {
        inorder(root);
        cout << endl;
    }
};

int main() {

    AVLTree tree;

    tree.insert(30);
    tree.insert(20);
    tree.insert(10);

    cout << "Inorder traversal: ";
    tree.display();

    return 0;
}