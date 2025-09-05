#include <iostream>
#include <unordered_set>
#include <string>
using namespace std;

// Assuming Comparable is int for testing
typedef int Comparable;

struct BinaryNode {
    Comparable element;
    BinaryNode* left;
    BinaryNode* right;

    BinaryNode(Comparable val) : element(val), left(nullptr), right(nullptr) {}
};

void printTree(BinaryNode* root) {
    if (root == nullptr) return;
    
    printTree(root->left);
    cout << root->element << " ";
    printTree(root->right);
    
}

int main() {
    /*
    // Manually construct this BST:
    //        4
    //       / \
    //      2   6
    //     / \ / \
    //    1  3 5  7
*/
    BinaryNode* root = new BinaryNode(4);
    root->left = new BinaryNode(2);
    root->right = new BinaryNode(6);
    root->left->left = new BinaryNode(1);
    root->left->right = new BinaryNode(3);
    root->right->left = new BinaryNode(5);
    root->right->right = new BinaryNode(7);

    cout << "In-order traversal of the BST: ";
    printTree(root);
    cout << endl;

    // Cleanup
    delete root->left->left;
    delete root->left->right;
    delete root->left;
    delete root->right->left;
    delete root->right->right;
    delete root->right;
    delete root;

    unordered_set<string> seenWords;

    // Insert some words
    seenWords.insert("apple");
    seenWords.insert("banana");
    seenWords.insert("orange");
    seenWords.insert("apple"); // Duplicate, won't be added again

    // Check if a word is in the set
    if (seenWords.count("banana")) {
        cout << "banana is in the set.\n";
    }

    // Remove a word
    seenWords.erase("orange");

    // Iterate over the set
    cout << "Words in the set:\n";
    for (const auto& word : seenWords) {
        cout << word << "\n";
    }

    return 0;
}