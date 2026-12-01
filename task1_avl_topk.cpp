// CS250 - Lab 12
// Task 1: AVL tree with top-k query and top-k deletion

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// one node of the AVL tree
struct Node {
    int key;
    int height;
    Node *left, *right;

    Node(int k) {
        key = k;
        height = 1;      // a new leaf has height 1
        left = right = nullptr;
    }
};

// ---------- small helpers ----------

int height(Node* n) {
    return n ? n->height : 0;
}

int balanceFactor(Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

void updateHeight(Node* n) {
    n->height = 1 + max(height(n->left), height(n->right));
}

// ---------- rotations ----------

// right rotation around y (used when the left side is too tall):
// x = y's left child moves up, y becomes x's right child,
// and x's old right subtree (B) is handed over to y as its new left subtree
Node* rotateRight(Node* y) {
    Node* x = y->left;
    Node* B = x->right;

    x->right = y;
    y->left = B;

    updateHeight(y);   // y is lower now so fix it first
    updateHeight(x);
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    Node* B = y->left;

    y->left = x;
    x->right = B;

    updateHeight(x);
    updateHeight(y);
    return y;
}

// checks the balance factor of n and rotates if it is out of range.
// returns the new root of this subtree.
Node* rebalance(Node* n) {
    updateHeight(n);
    int bf = balanceFactor(n);

    // left heavy
    if (bf > 1) {
        if (balanceFactor(n->left) < 0) {
            cout << "   [rebalance] Left-Right case at node " << n->key << endl;
            n->left = rotateLeft(n->left);   // LR: first turn it into LL
        } else {
            cout << "   [rebalance] Left-Left case at node " << n->key << endl;
        }
        return rotateRight(n);
    }

    // right heavy
    if (bf < -1) {
        if (balanceFactor(n->right) > 0) {
            cout << "   [rebalance] Right-Left case at node " << n->key << endl;
            n->right = rotateRight(n->right);   // RL: first turn it into RR
        } else {
            cout << "   [rebalance] Right-Right case at node " << n->key << endl;
        }
        return rotateLeft(n);
    }

    return n;   // already balanced
}

// ---------- insert / delete ----------

Node* insert(Node* root, int key, bool& added) {
    if (root == nullptr) {
        added = true;
        return new Node(key);
    }

    if (key < root->key)
        root->left = insert(root->left, key, added);
    else if (key > root->key)
        root->right = insert(root->right, key, added);
    else {
        added = false;   // duplicate, ignore it
        return root;
    }

    return rebalance(root);
}

Node* minNode(Node* n) {
    while (n->left) n = n->left;
    return n;
}

Node* removeKey(Node* root, int key) {
    if (root == nullptr) return nullptr;

    if (key < root->key)
        root->left = removeKey(root->left, key);
    else if (key > root->key)
        root->right = removeKey(root->right, key);
    else {
        // found the node to delete
        if (root->left == nullptr || root->right == nullptr) {
            // zero or one child
            Node* child = root->left ? root->left : root->right;
            delete root;
            return child;
        }
        // two children: copy inorder successor and delete that one instead
        Node* succ = minNode(root->right);
        root->key = succ->key;
        root->right = removeKey(root->right, succ->key);
    }

    return rebalance(root);
}

// ---------- printing ----------

// prints the tree sideways (right child on top, left child at the bottom)
// so you can tilt your head left and read it like a normal tree
void printTree(Node* root, int space = 0) {
    if (root == nullptr) return;
    space += 8;
    printTree(root->right, space);
    cout << string(space - 8, ' ') << root->key
         << " (h=" << root->height << ", bf=" << balanceFactor(root) << ")" << endl;
    printTree(root->left, space);
}

void showTree(Node* root) {
    cout << "   ---- tree now ----" << endl;
    if (root == nullptr) cout << "   (empty)" << endl;
    else printTree(root);
    cout << "   ------------------" << endl;
}

// ---------- top-k queries ----------

// reverse inorder = largest to smallest, stop once we have k
void collectLargest(Node* n, int k, vector<int>& out) {
    if (n == nullptr || (int)out.size() >= k) return;
    collectLargest(n->right, k, out);
    if ((int)out.size() < k) out.push_back(n->key);
    collectLargest(n->left, k, out);
}

// normal inorder = smallest to largest
void collectSmallest(Node* n, int k, vector<int>& out) {
    if (n == nullptr || (int)out.size() >= k) return;
    collectSmallest(n->left, k, out);
    if ((int)out.size() < k) out.push_back(n->key);
    collectSmallest(n->right, k, out);
}

int countNodes(Node* n) {
    return n ? 1 + countNodes(n->left) + countNodes(n->right) : 0;
}

// criterion: 1 = maximum, 2 = minimum, 3 = sum of the k largest
vector<int> getTopK(Node* root, int k, int criterion) {
    vector<int> res;
    if (criterion == 2) collectSmallest(root, k, res);
    else collectLargest(root, k, res);   // max and sum both use the largest ones
    return res;
}

string criterionName(int c) {
    if (c == 1) return "maximum";
    if (c == 2) return "minimum";
    return "sum (of the k largest)";
}

void queryTopK(Node* root, int k, int criterion) {
    int total = countNodes(root);
    if (total == 0) {
        cout << "Tree is empty, nothing to query." << endl;
        return;
    }
    if (k > total) {
        cout << "Only " << total << " elements in the tree, using k = " << total << endl;
        k = total;
    }

    vector<int> res = getTopK(root, k, criterion);

    cout << "Top " << k << " by " << criterionName(criterion) << ": ";
    for (int x : res) cout << x << " ";
    cout << endl;

    if (criterion == 3) {
        int sum = 0;
        for (int x : res) sum += x;
        cout << "Sum = " << sum << endl;
    }
}

// delete the top k one by one, printing the tree after each delete
Node* deleteTopK(Node* root, int k, int criterion) {
    int total = countNodes(root);
    if (total == 0) {
        cout << "Tree is empty, nothing to delete." << endl;
        return root;
    }
    if (k > total) {
        cout << "Only " << total << " elements in the tree, using k = " << total << endl;
        k = total;
    }

    // grab the keys first, because the tree changes as we delete
    vector<int> victims = getTopK(root, k, criterion);

    for (int key : victims) {
        cout << "Deleting " << key << endl;
        root = removeKey(root, key);
        showTree(root);
    }
    return root;
}

// ---------- main ----------

int main() {
    Node* root = nullptr;
    int choice;

    do {
        cout << "\n===== AVL Tree (Top-k) =====" << endl;
        cout << "1. Insert multiple elements" << endl;
        cout << "2. Query top k" << endl;
        cout << "3. Delete top k" << endl;
        cout << "4. Print tree" << endl;
        cout << "5. Exit" << endl;
        cout << "Choice: ";
        if (!(cin >> choice)) {   // bad input or input ended, don't loop forever
            cout << "\nInput ended, exiting." << endl;
            break;
        }

        if (choice == 1) {
            int n;
            cout << "How many elements? ";
            cin >> n;
            cout << "Enter " << n << " values: ";
            for (int i = 0; i < n; i++) {
                int val;
                cin >> val;
                bool added = false;
                cout << "Inserting " << val << endl;
                root = insert(root, val, added);
                if (!added) cout << "   " << val << " is already in the tree, skipped" << endl;
                showTree(root);
            }
        }
        else if (choice == 2 || choice == 3) {
            int k, c;
            cout << "Criterion (1 = max, 2 = min, 3 = sum): ";
            cin >> c;
            cout << "Value of k: ";
            cin >> k;

            if (c < 1 || c > 3 || k <= 0) {
                cout << "Invalid criterion or k." << endl;
                continue;
            }

            if (choice == 2) queryTopK(root, k, c);
            else root = deleteTopK(root, k, c);
        }
        else if (choice == 4) {
            showTree(root);
        }
        else if (choice != 5) {
            cout << "Invalid choice." << endl;
        }

    } while (choice != 5);

    cout << "Bye!" << endl;
    return 0;
}
