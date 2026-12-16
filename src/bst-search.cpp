#include "../include/bst_search.h"

BinaryTree::BinaryTree() : root(nullptr) {}


TreeNode* BinaryTree::search(TreeNode* node, int targetId) {
    
    if (node == nullptr || node->data == targetId)
        return node;

    
    if (targetId < node->data)
        return search(node->left, targetId);

    
    return search(node->right, targetId);
}


TreeNode* BinaryTree::search(int targetId) {
    return search(root, targetId);
}